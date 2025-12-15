#include "computeworker.h"

#include <QElapsedTimer>

#include <algorithm>

ComputeWorker::ComputeWorker(QObject *parent)
    : QObject(parent)
{}

const ComputeEngine *ComputeWorker::engineFor(EngineKind kind) const
{
    switch (kind) {
    case EngineKind::Serial:
        return &serial_;
    case EngineKind::OpenMP:
        return &openmp_;
    case EngineKind::ThreadPool:
        return &threadPool_;
    }
    return &serial_;
}

void ComputeWorker::cancel()
{
    cancelRequested_.store(true, std::memory_order_relaxed);
}

void ComputeWorker::render(RenderRequest request)
{
    cancelRequested_.store(false, std::memory_order_relaxed);

    QImage image;
    RenderStats stats;
    stats.engine = request.engine;
    stats.threadCount = request.threadCount;

    const ComputeEngine *engine = engineFor(request.engine);
    if (!engine) {
        emit statusMessage(QStringLiteral("No compute engine."));
        emit renderCanceled();
        return;
    }

    ProgressCallbacks progress;
    progress.tileStarted = [this](const QRect &rect) { emit renderTileStarted(rect); };
    progress.tileFinished = [this](const QRect &rect) { emit renderTileFinished(rect); };
    progress.tileImageReady = [this](const QRect &rect, const QImage &tile) {
        emit renderTileImageReady(rect, tile);
    };

    QElapsedTimer timer;
    timer.start();
    engine->compute(image, request, &cancelRequested_, progress);
    stats.elapsedMs = timer.elapsed();

    if (cancelRequested_.load(std::memory_order_relaxed)) {
        emit renderCanceled();
        return;
    }

    emit renderFinished(image, stats);
}

void ComputeWorker::benchmark(BenchmarkRequest request)
{
    cancelRequested_.store(false, std::memory_order_relaxed);

    QVector<int> threadCounts = request.threadCounts;
    if (threadCounts.isEmpty()) {
        threadCounts = QVector<int>({1, 2, 4, 8});
    }
    for (int &t : threadCounts) {
        t = std::max(1, t);
    }

    request.options.progressiveTiles = false;

    QVector<BenchmarkPoint> points;

    QImage image;
    const ProgressCallbacks noProgress;

    RenderRequest serialReq;
    serialReq.engine = EngineKind::Serial;
    serialReq.params = request.params;
    serialReq.view = request.view;
    serialReq.threadCount = 1;
    serialReq.options = request.options;

    QElapsedTimer timer;
    timer.start();
    serial_.compute(image, serialReq, &cancelRequested_, noProgress);
    const qint64 baselineMs = timer.elapsed();

    if (cancelRequested_.load(std::memory_order_relaxed)) {
        emit benchmarkCanceled();
        return;
    }

    BenchmarkPoint baselinePoint;
    baselinePoint.engine = EngineKind::Serial;
    baselinePoint.threadCount = 1;
    baselinePoint.elapsedMs = baselineMs;
    baselinePoint.speedup = 1.0;
    baselinePoint.efficiency = 1.0;
    points.push_back(baselinePoint);

    const int totalRuns = 1 + threadCounts.size() * 2;
    int currentRun = 1;

    auto runEngine = [&](EngineKind engineKind, int threads) -> qint64 {
        RenderRequest req;
        req.engine = engineKind;
        req.params = request.params;
        req.view = request.view;
        req.threadCount = threads;
        req.options = request.options;

        const ComputeEngine *engine = engineFor(engineKind);
        if (!engine) {
            return 0;
        }

        timer.restart();
        engine->compute(image, req, &cancelRequested_, noProgress);
        return timer.elapsed();
    };

    for (const int threads : threadCounts) {
        if (cancelRequested_.load(std::memory_order_relaxed)) {
            emit benchmarkCanceled();
            return;
        }

        emit benchmarkProgress(QStringLiteral("OpenMP (%1 threads)").arg(threads), currentRun++, totalRuns);
        const qint64 ms = runEngine(EngineKind::OpenMP, threads);

        BenchmarkPoint point;
        point.engine = EngineKind::OpenMP;
        point.threadCount = threads;
        point.elapsedMs = ms;
        point.speedup = ms > 0 ? static_cast<double>(baselineMs) / static_cast<double>(ms) : 0.0;
        point.efficiency = threads > 0 ? point.speedup / static_cast<double>(threads) : 0.0;
        points.push_back(point);
    }

    for (const int threads : threadCounts) {
        if (cancelRequested_.load(std::memory_order_relaxed)) {
            emit benchmarkCanceled();
            return;
        }

        emit benchmarkProgress(QStringLiteral("QThreadPool (%1 threads)").arg(threads), currentRun++, totalRuns);
        const qint64 ms = runEngine(EngineKind::ThreadPool, threads);

        BenchmarkPoint point;
        point.engine = EngineKind::ThreadPool;
        point.threadCount = threads;
        point.elapsedMs = ms;
        point.speedup = ms > 0 ? static_cast<double>(baselineMs) / static_cast<double>(ms) : 0.0;
        point.efficiency = threads > 0 ? point.speedup / static_cast<double>(threads) : 0.0;
        points.push_back(point);
    }

    emit benchmarkFinished(points, baselineMs);
}

