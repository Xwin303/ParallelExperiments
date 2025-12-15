#pragma once

#include "computeengine.h"

#include <QObject>
#include <QVector>

#include <atomic>

struct BenchmarkRequest
{
    MandelbrotParams params;
    MandelbrotView view;
    ComputeOptions options;
    QVector<int> threadCounts;
    int fixedThreadCount = 8;
};

struct BenchmarkPoint
{
    EngineKind engine = EngineKind::Serial;
    int threadCount = 1;
    qint64 elapsedMs = 0;
    double speedup = 1.0;
    double efficiency = 1.0;
};

class ComputeWorker final : public QObject
{
    Q_OBJECT

public:
    explicit ComputeWorker(QObject *parent = nullptr);

public slots:
    void render(RenderRequest request);
    void benchmark(BenchmarkRequest request);
    void cancel();

signals:
    void renderTileStarted(const QRect &rect);
    void renderTileFinished(const QRect &rect);
    void renderTileImageReady(const QRect &rect, const QImage &tile);
    void renderFinished(const QImage &image, const RenderStats &stats);
    void renderCanceled();

    void benchmarkProgress(const QString &label, int current, int total);
    void benchmarkFinished(const QVector<BenchmarkPoint> &points, qint64 baselineMs);
    void benchmarkCanceled();

    void statusMessage(const QString &message);

private:
    const ComputeEngine *engineFor(EngineKind kind) const;

    SerialEngine serial_;
    OpenMPEngine openmp_;
    ThreadPoolEngine threadPool_;

    std::atomic_bool cancelRequested_{false};
};

Q_DECLARE_METATYPE(BenchmarkRequest)
Q_DECLARE_METATYPE(BenchmarkPoint)
Q_DECLARE_METATYPE(QVector<BenchmarkPoint>)

