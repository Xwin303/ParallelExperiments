#include "computeengine.h"

#include "mandelbrot.h"

#include <QSemaphore>
#include <QRunnable>
#include <QThreadPool>

#include <algorithm>
#include <cstring>
#include <vector>

#ifdef _OPENMP
#include <omp.h>
#endif

static void ensureRgb32Image(QImage &image, int width, int height)
{
    if (image.size() == QSize(width, height) && image.format() == QImage::Format_RGB32) {
        return;
    }
    image = QImage(width, height, QImage::Format_RGB32);
}

QString engineKindDisplayName(EngineKind kind)
{
    switch (kind) {
    case EngineKind::Serial:
        return QStringLiteral("Serial");
    case EngineKind::OpenMP:
        return QStringLiteral("OpenMP");
    case EngineKind::ThreadPool:
        return QStringLiteral("QThreadPool");
    }
    return QStringLiteral("Unknown");
}

EngineKind SerialEngine::kind() const
{
    return EngineKind::Serial;
}

QString SerialEngine::name() const
{
    return engineKindDisplayName(kind());
}

bool SerialEngine::supportsThreadCount() const
{
    return false;
}

void SerialEngine::compute(QImage &target,
                           const RenderRequest &request,
                           const std::atomic_bool *cancel,
                           const ProgressCallbacks &progress) const
{
    Q_UNUSED(progress);

    ensureRgb32Image(target, request.params.width, request.params.height);
    mandelbrot::renderRect(reinterpret_cast<QRgb *>(target.bits()),
                           target.bytesPerLine(),
                           request.params,
                           request.view,
                           QRect(0, 0, request.params.width, request.params.height),
                           cancel);
}

EngineKind OpenMPEngine::kind() const
{
    return EngineKind::OpenMP;
}

QString OpenMPEngine::name() const
{
    return engineKindDisplayName(kind());
}

bool OpenMPEngine::supportsThreadCount() const
{
    return true;
}

void OpenMPEngine::compute(QImage &target,
                           const RenderRequest &request,
                           const std::atomic_bool *cancel,
                           const ProgressCallbacks &progress) const
{
    Q_UNUSED(progress);

    ensureRgb32Image(target, request.params.width, request.params.height);

#ifdef _OPENMP
    const int threads = std::max(1, request.threadCount);

    if (threads <= 1) {
        mandelbrot::renderRect(reinterpret_cast<QRgb *>(target.bits()),
                               target.bytesPerLine(),
                               request.params,
                               request.view,
                               QRect(0, 0, request.params.width, request.params.height),
                               cancel);
        return;
    }

    const int width = request.params.width;
    const int height = request.params.height;

    if (request.options.ompSchedule == OpenMPScheduleKind::Dynamic) {
#pragma omp parallel for num_threads(threads) schedule(dynamic, 1)
        for (int y = 0; y < height; ++y) {
            if (cancel && cancel->load(std::memory_order_relaxed)) {
                continue;
            }
            mandelbrot::renderRect(reinterpret_cast<QRgb *>(target.bits()),
                                   target.bytesPerLine(),
                                   request.params,
                                   request.view,
                                   QRect(0, y, width, 1),
                                   cancel);
        }
    } else {
#pragma omp parallel for num_threads(threads) schedule(static)
        for (int y = 0; y < height; ++y) {
            if (cancel && cancel->load(std::memory_order_relaxed)) {
                continue;
            }
            mandelbrot::renderRect(reinterpret_cast<QRgb *>(target.bits()),
                                   target.bytesPerLine(),
                                   request.params,
                                   request.view,
                                   QRect(0, y, width, 1),
                                   cancel);
        }
    }
#else
    mandelbrot::renderRect(reinterpret_cast<QRgb *>(target.bits()),
                           target.bytesPerLine(),
                           request.params,
                           request.view,
                           QRect(0, 0, request.params.width, request.params.height),
                           cancel);
#endif
}

EngineKind ThreadPoolEngine::kind() const
{
    return EngineKind::ThreadPool;
}

QString ThreadPoolEngine::name() const
{
    return engineKindDisplayName(kind());
}

bool ThreadPoolEngine::supportsThreadCount() const
{
    return true;
}

class TileTask final : public QRunnable
{
public:
    TileTask(QRgb *buffer,
             int bytesPerLine,
             MandelbrotParams params,
             MandelbrotView view,
             QRect rect,
             const std::atomic_bool *cancel,
             bool progressiveTiles,
             ProgressCallbacks progress,
             QSemaphore *done)
        : buffer_(buffer)
        , bytesPerLine_(bytesPerLine)
        , params_(std::move(params))
        , view_(std::move(view))
        , rect_(std::move(rect))
        , cancel_(cancel)
        , progressiveTiles_(progressiveTiles)
        , progress_(std::move(progress))
        , done_(done)
    {}

    void run() override
    {
        if (progress_.tileStarted) {
            progress_.tileStarted(rect_);
        }

        if (!(cancel_ && cancel_->load(std::memory_order_relaxed))) {
            mandelbrot::renderRect(buffer_, bytesPerLine_, params_, view_, rect_, cancel_);
        }

        if (progressiveTiles_ && progress_.tileImageReady) {
            QImage tile(rect_.width(), rect_.height(), QImage::Format_RGB32);
            for (int dy = 0; dy < rect_.height(); ++dy) {
                const int y = rect_.y() + dy;
                const auto *srcRow = reinterpret_cast<const uchar *>(buffer_) + y * bytesPerLine_
                    + rect_.x() * static_cast<int>(sizeof(QRgb));
                auto *dstRow = tile.scanLine(dy);
                std::memcpy(dstRow, srcRow, static_cast<size_t>(rect_.width()) * sizeof(QRgb));
            }
            progress_.tileImageReady(rect_, tile);
        }

        if (progress_.tileFinished) {
            progress_.tileFinished(rect_);
        }

        if (done_) {
            done_->release(1);
        }
    }

private:
    QRgb *buffer_ = nullptr;
    int bytesPerLine_ = 0;
    MandelbrotParams params_;
    MandelbrotView view_;
    QRect rect_;
    const std::atomic_bool *cancel_ = nullptr;
    bool progressiveTiles_ = false;
    ProgressCallbacks progress_;
    QSemaphore *done_ = nullptr;
};

void ThreadPoolEngine::compute(QImage &target,
                               const RenderRequest &request,
                               const std::atomic_bool *cancel,
                               const ProgressCallbacks &progress) const
{
    ensureRgb32Image(target, request.params.width, request.params.height);

    const int width = request.params.width;
    const int height = request.params.height;
    const int tileSize = std::clamp(request.options.tileSize, 8, 512);
    const int threads = std::max(1, request.threadCount);

    QThreadPool pool;
    pool.setMaxThreadCount(threads);

    std::vector<QRect> tiles;
    tiles.reserve(static_cast<size_t>(((width + tileSize - 1) / tileSize) * ((height + tileSize - 1) / tileSize)));

    for (int y = 0; y < height; y += tileSize) {
        for (int x = 0; x < width; x += tileSize) {
            tiles.emplace_back(x, y, std::min(tileSize, width - x), std::min(tileSize, height - y));
        }
    }

    QSemaphore done(0);
    const bool progressiveTiles = request.options.progressiveTiles && static_cast<bool>(progress.tileImageReady);

    const auto bytesPerLine = target.bytesPerLine();
    auto *buffer = reinterpret_cast<QRgb *>(target.bits());

    for (const QRect &rect : tiles) {
        auto *task = new TileTask(buffer,
                                  bytesPerLine,
                                  request.params,
                                  request.view,
                                  rect,
                                  cancel,
                                  progressiveTiles,
                                  progress,
                                  &done);
        task->setAutoDelete(true);
        pool.start(task);
    }

    done.acquire(static_cast<int>(tiles.size()));
    pool.waitForDone();
}
