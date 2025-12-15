#pragma once

#include "mandelbrot.h"

#include <QImage>
#include <QObject>
#include <QString>

#include <atomic>
#include <functional>

enum class EngineKind
{
    Serial = 0,
    OpenMP,
    ThreadPool,
};

QString engineKindDisplayName(EngineKind kind);

enum class OpenMPScheduleKind
{
    Static = 0,
    Dynamic,
};

struct ComputeOptions
{
    OpenMPScheduleKind ompSchedule = OpenMPScheduleKind::Dynamic;
    int ompChunkSize = 1;

    int tileSize = 64;
    bool progressiveTiles = true;
};

struct RenderRequest
{
    EngineKind engine = EngineKind::Serial;
    MandelbrotParams params;
    MandelbrotView view;
    int threadCount = 1;
    ComputeOptions options;
};

struct RenderStats
{
    EngineKind engine = EngineKind::Serial;
    int threadCount = 1;
    qint64 elapsedMs = 0;
};

using TileStartedCallback = std::function<void(const QRect &)>;
using TileFinishedCallback = std::function<void(const QRect &)>;
using TileImageCallback = std::function<void(const QRect &, const QImage &)>;

struct ProgressCallbacks
{
    TileStartedCallback tileStarted;
    TileFinishedCallback tileFinished;
    TileImageCallback tileImageReady;
};

class ComputeEngine
{
public:
    virtual ~ComputeEngine() = default;

    virtual EngineKind kind() const = 0;
    virtual QString name() const = 0;
    virtual bool supportsThreadCount() const = 0;

    virtual void compute(QImage &target,
                         const RenderRequest &request,
                         const std::atomic_bool *cancel,
                         const ProgressCallbacks &progress) const = 0;
};

class SerialEngine final : public ComputeEngine
{
public:
    EngineKind kind() const override;
    QString name() const override;
    bool supportsThreadCount() const override;

    void compute(QImage &target,
                 const RenderRequest &request,
                 const std::atomic_bool *cancel,
                 const ProgressCallbacks &progress) const override;
};

class OpenMPEngine final : public ComputeEngine
{
public:
    EngineKind kind() const override;
    QString name() const override;
    bool supportsThreadCount() const override;

    void compute(QImage &target,
                 const RenderRequest &request,
                 const std::atomic_bool *cancel,
                 const ProgressCallbacks &progress) const override;
};

class ThreadPoolEngine final : public ComputeEngine
{
public:
    EngineKind kind() const override;
    QString name() const override;
    bool supportsThreadCount() const override;

    void compute(QImage &target,
                 const RenderRequest &request,
                 const std::atomic_bool *cancel,
                 const ProgressCallbacks &progress) const override;
};

Q_DECLARE_METATYPE(EngineKind)
Q_DECLARE_METATYPE(OpenMPScheduleKind)
Q_DECLARE_METATYPE(ComputeOptions)
Q_DECLARE_METATYPE(RenderRequest)
Q_DECLARE_METATYPE(RenderStats)
