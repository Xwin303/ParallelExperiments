#include "mainwindow.h"

#include "renderwidget.h"

#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLegend>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QSpinBox>
#include <QSplitter>
#include <QTabWidget>
#include <QThread>
#include <QVBoxLayout>

#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("Parallel Experiment - Mandelbrot"));
    resize(1500, 900);
    setMinimumSize(1300, 820);

    const QColor bg(QStringLiteral("#121212"));
    const QColor panel(QStringLiteral("#1E1E1E"));
    const QColor primary(QStringLiteral("#03DAC6"));
    const QColor slate(QStringLiteral("#90A4AE"));
    const QColor text(QStringLiteral("#FFFFFF"));
    const QColor grid(QStringLiteral("#2A2A2A"));

    params_.width = 800;
    params_.height = 600;
    params_.maxIterations = 500;

    auto *central = new QWidget(this);
    auto *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(8, 8, 8, 8);

    auto *splitter = new QSplitter(Qt::Horizontal, central);
    mainLayout->addWidget(splitter);
    setCentralWidget(central);

    // ---- Left panel ----
    auto *leftContainer = new QWidget(splitter);
    auto *leftLayout = new QVBoxLayout(leftContainer);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    auto *controlsBox = new QGroupBox(tr("Controls"), leftContainer);
    auto *controlsLayout = new QFormLayout(controlsBox);
    controlsLayout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    controlsLayout->setRowWrapPolicy(QFormLayout::WrapLongRows);

    engineCombo_ = new QComboBox(controlsBox);
    engineCombo_->addItem(tr("Serial"), static_cast<int>(EngineKind::Serial));
    engineCombo_->addItem(tr("OpenMP"), static_cast<int>(EngineKind::OpenMP));
    engineCombo_->addItem(tr("QThreadPool (Tiles)"), static_cast<int>(EngineKind::ThreadPool));
    engineCombo_->setMinimumWidth(220);
    engineCombo_->setToolTip(tr("Select the compute engine.\n\n"
                                "Serial: single-thread baseline\n"
                                "OpenMP: parallel for on scanlines\n"
                                "QThreadPool: tiled tasks"));
    controlsLayout->addRow(tr("Engine"), engineCombo_);

    threadsSpin_ = new QSpinBox(controlsBox);
    threadsSpin_->setRange(1, 64);
    const int ideal = std::max(1, QThread::idealThreadCount());
    threadsSpin_->setValue(std::min(ideal, 8));
    threadsSpin_->setToolTip(tr("Thread count (only used by OpenMP / QThreadPool)."));
    controlsLayout->addRow(tr("Threads"), threadsSpin_);

    resolutionCombo_ = new QComboBox(controlsBox);
    resolutionCombo_->addItem(tr("800 x 600"), QSize(800, 600));
    resolutionCombo_->addItem(tr("1920 x 1080"), QSize(1920, 1080));
    resolutionCombo_->addItem(tr("3840 x 2160 (4K)"), QSize(3840, 2160));
    controlsLayout->addRow(tr("Resolution"), resolutionCombo_);

    iterationsSpin_ = new QSpinBox(controlsBox);
    iterationsSpin_->setRange(50, 5000);
    iterationsSpin_->setSingleStep(50);
    iterationsSpin_->setValue(params_.maxIterations);
    iterationsSpin_->setToolTip(tr("Max iterations per pixel.\nHigher = more detail, slower."));
    controlsLayout->addRow(tr("Max Iterations"), iterationsSpin_);

    ompScheduleCombo_ = new QComboBox(controlsBox);
    ompScheduleCombo_->addItem(tr("static"), static_cast<int>(OpenMPScheduleKind::Static));
    ompScheduleCombo_->addItem(tr("dynamic"), static_cast<int>(OpenMPScheduleKind::Dynamic));
    ompScheduleCombo_->setCurrentIndex(1);
    ompScheduleCombo_->setToolTip(tr("OpenMP work scheduling (only used when Engine = OpenMP).\n"
                                     "dynamic usually balances better."));
    controlsLayout->addRow(tr("OpenMP schedule"), ompScheduleCombo_);

    tileSizeSpin_ = new QSpinBox(controlsBox);
    tileSizeSpin_->setRange(16, 512);
    tileSizeSpin_->setSingleStep(16);
    tileSizeSpin_->setValue(64);
    tileSizeSpin_->setToolTip(tr("Tile size for QThreadPool (only used when Engine = QThreadPool).\n"
                                 "Smaller tiles balance better but add overhead."));
    controlsLayout->addRow(tr("Tile size"), tileSizeSpin_);

    progressiveTilesCheck_ = new QCheckBox(tr("Progressive tiles (demo)"), controlsBox);
    progressiveTilesCheck_->setChecked(true);
    progressiveTilesCheck_->setToolTip(tr("Show tiles as they complete (demo).\n"
                                          "Adds overhead; disable for fair benchmarking."));
    controlsLayout->addRow(QString(), progressiveTilesCheck_);

    leftLayout->addWidget(controlsBox);

    auto *runBox = new QGroupBox(tr("Run"), leftContainer);
    auto *runLayout = new QVBoxLayout(runBox);
    auto *runButtonsLayout = new QHBoxLayout();

    startButton_ = new QPushButton(tr("Start Render"), runBox);
    benchmarkButton_ = new QPushButton(tr("Auto Benchmark"), runBox);
    cancelButton_ = new QPushButton(tr("Cancel"), runBox);
    cancelButton_->setEnabled(false);

    startButton_->setProperty("accent", true);
    benchmarkButton_->setProperty("accent", true);
    cancelButton_->setProperty("danger", true);

    runButtonsLayout->addWidget(startButton_);
    runButtonsLayout->addWidget(benchmarkButton_);
    runButtonsLayout->addWidget(cancelButton_);
    runLayout->addLayout(runButtonsLayout);

    progressBar_ = new QProgressBar(runBox);
    progressBar_->setVisible(false);
    progressBar_->setRange(0, 1);
    progressBar_->setValue(0);
    progressBar_->setTextVisible(true);
    progressBar_->setMinimumHeight(18);
    runLayout->addWidget(progressBar_);

    leftLayout->addWidget(runBox);

    auto *resultsBox = new QGroupBox(tr("Results"), leftContainer);
    auto *resultsLayout = new QFormLayout(resultsBox);
    resultsLayout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    resultsLayout->setRowWrapPolicy(QFormLayout::WrapLongRows);

    timeLabel_ = new QLabel(tr("-"), resultsBox);
    speedupLabel_ = new QLabel(tr("-"), resultsBox);
    efficiencyLabel_ = new QLabel(tr("-"), resultsBox);
    statusLabel_ = new QLabel(tr("Ready."), resultsBox);

    resultsLayout->addRow(tr("Time (ms)"), timeLabel_);
    resultsLayout->addRow(tr("Speedup"), speedupLabel_);
    resultsLayout->addRow(tr("Efficiency"), efficiencyLabel_);
    resultsLayout->addRow(tr("Status"), statusLabel_);

    leftLayout->addWidget(resultsBox);

    // Charts (tabs)
    auto *chartTabs = new QTabWidget(leftContainer);

    // Time chart
    timeBarSet_ = new QBarSet(tr("ms"));
    *timeBarSet_ << 0 << 0 << 0;
    timeBarSet_->setColor(primary);
    timeBarSet_->setBorderColor(primary);
    timeBarSeries_ = new QBarSeries();
    timeBarSeries_->append(timeBarSet_);

    timeChart_ = new QChart();
    timeChart_->addSeries(timeBarSeries_);
    timeChart_->setTitle(tr("Time (ms)"));
    timeChart_->setTitleBrush(QBrush(text));
    timeChart_->setBackgroundBrush(QBrush(panel));
    timeChart_->setPlotAreaBackgroundVisible(true);
    timeChart_->setPlotAreaBackgroundBrush(QBrush(bg));
    timeChart_->setBackgroundRoundness(10);
    timeChart_->setMargins(QMargins(18, 18, 18, 18));
    timeChart_->legend()->setVisible(false);

    auto *timeAxisX = new QBarCategoryAxis();
    timeAxisX->append(QStringList({tr("Serial"), tr("OpenMP"), tr("QThreadPool")}));
    timeAxisX->setLabelsBrush(QBrush(text));
    timeAxisX->setLinePen(QPen(grid, 1));
    timeAxisX->setLabelsAngle(-20);
    timeChart_->addAxis(timeAxisX, Qt::AlignBottom);
    timeBarSeries_->attachAxis(timeAxisX);

    timeAxisY_ = new QValueAxis();
    timeAxisY_->setRange(0, 1);
    timeAxisY_->setLabelFormat("%.0f");
    timeAxisY_->setLabelsBrush(QBrush(text));
    timeAxisY_->setLinePen(QPen(grid, 1));
    QPen gridPen(grid, 1, Qt::DotLine);
    timeAxisY_->setGridLinePen(gridPen);
    timeChart_->addAxis(timeAxisY_, Qt::AlignLeft);
    timeBarSeries_->attachAxis(timeAxisY_);

    timeChartView_ = new QChartView(timeChart_);
    timeChartView_->setRenderHint(QPainter::Antialiasing);
    timeChartView_->setBackgroundBrush(QBrush(panel));
    chartTabs->addTab(timeChartView_, tr("Time"));

    // Speedup chart
    speedupChart_ = new QChart();
    speedupChart_->setTitle(tr("Speedup vs Threads"));
    speedupChart_->setTitleBrush(QBrush(text));
    speedupChart_->setBackgroundBrush(QBrush(panel));
    speedupChart_->setPlotAreaBackgroundVisible(true);
    speedupChart_->setPlotAreaBackgroundBrush(QBrush(bg));
    speedupChart_->setBackgroundRoundness(10);
    speedupChart_->setMargins(QMargins(22, 18, 18, 18));

    openmpSeries_ = new QLineSeries();
    openmpSeries_->setName(tr("OpenMP"));
    openmpSeries_->setPointsVisible(true);
    QPen primaryPen(primary, 2);
    openmpSeries_->setPen(primaryPen);

    threadPoolSeries_ = new QLineSeries();
    threadPoolSeries_->setName(tr("QThreadPool"));
    threadPoolSeries_->setPointsVisible(true);
    QPen dashedPen(slate, 2, Qt::DashLine);
    threadPoolSeries_->setPen(dashedPen);

    speedupChart_->addSeries(openmpSeries_);
    speedupChart_->addSeries(threadPoolSeries_);
    speedupChart_->legend()->setVisible(true);
    speedupChart_->legend()->setLabelColor(text);

    speedupAxisX_ = new QValueAxis();
    speedupAxisX_->setTitleText(tr("Threads"));
    speedupAxisX_->setLabelFormat("%.0f");
    speedupAxisX_->setRange(1, 8);
    speedupAxisX_->setLabelsBrush(QBrush(text));
    speedupAxisX_->setTitleBrush(QBrush(text));
    speedupAxisX_->setLinePen(QPen(grid, 1));

    speedupAxisY_ = new QValueAxis();
    speedupAxisY_->setTitleText(tr("Speedup"));
    speedupAxisY_->setLabelFormat("%.2f");
    speedupAxisY_->setRange(0, 1.2);
    speedupAxisY_->setLabelsBrush(QBrush(text));
    speedupAxisY_->setTitleBrush(QBrush(text));
    speedupAxisY_->setLinePen(QPen(grid, 1));
    speedupAxisY_->setGridLinePen(gridPen);

    speedupChart_->addAxis(speedupAxisX_, Qt::AlignBottom);
    speedupChart_->addAxis(speedupAxisY_, Qt::AlignLeft);
    openmpSeries_->attachAxis(speedupAxisX_);
    openmpSeries_->attachAxis(speedupAxisY_);
    threadPoolSeries_->attachAxis(speedupAxisX_);
    threadPoolSeries_->attachAxis(speedupAxisY_);

    speedupChartView_ = new QChartView(speedupChart_);
    speedupChartView_->setRenderHint(QPainter::Antialiasing);
    speedupChartView_->setBackgroundBrush(QBrush(panel));
    chartTabs->addTab(speedupChartView_, tr("Speedup"));
    chartTabs->setFixedHeight(300);

    leftLayout->addWidget(chartTabs);
    leftLayout->addStretch(1);

    leftContainer->setFixedWidth(520);
    splitter->addWidget(leftContainer);

    // ---- Right panel ----
    renderWidget_ = new RenderWidget(splitter);
    splitter->addWidget(renderWidget_);
    splitter->setStretchFactor(1, 1);
    splitter->setChildrenCollapsible(false);
    splitter->setSizes(QList<int>({520, 980}));

    // Default view
    MandelbrotView view;
    view.centerX = -0.5;
    view.centerY = 0.0;
    view.unitsPerPixel = 3.5 / static_cast<double>(params_.width);
    renderWidget_->setView(view);

    // Worker thread
    workerThread_ = new QThread(this);
    worker_ = new ComputeWorker();
    worker_->moveToThread(workerThread_);
    connect(workerThread_, &QThread::finished, worker_, &QObject::deleteLater);

    connect(this, &MainWindow::requestRender, worker_, &ComputeWorker::render, Qt::QueuedConnection);
    connect(this, &MainWindow::requestBenchmark, worker_, &ComputeWorker::benchmark, Qt::QueuedConnection);
    connect(this, &MainWindow::requestCancel, worker_, &ComputeWorker::cancel, Qt::DirectConnection);

    connect(worker_, &ComputeWorker::renderTileStarted, renderWidget_, &RenderWidget::onTileStarted);
    connect(worker_, &ComputeWorker::renderTileFinished, renderWidget_, &RenderWidget::onTileFinished);
    connect(worker_, &ComputeWorker::renderTileImageReady, renderWidget_, &RenderWidget::onTileImageReady);

    connect(worker_, &ComputeWorker::renderFinished, this, &MainWindow::onRenderFinished);
    connect(worker_, &ComputeWorker::renderCanceled, this, &MainWindow::onRenderCanceled);

    connect(worker_, &ComputeWorker::benchmarkProgress, this, &MainWindow::onBenchmarkProgress);
    connect(worker_, &ComputeWorker::benchmarkFinished, this, &MainWindow::onBenchmarkFinished);
    connect(worker_, &ComputeWorker::benchmarkCanceled, this, &MainWindow::onBenchmarkCanceled);

    connect(worker_, &ComputeWorker::statusMessage, this, [this](const QString &msg) {
        statusLabel_->setText(msg);
    });

    workerThread_->start();

    // UI wiring
    connect(startButton_, &QPushButton::clicked, this, &MainWindow::startRender);
    connect(benchmarkButton_, &QPushButton::clicked, this, &MainWindow::startBenchmark);
    connect(cancelButton_, &QPushButton::clicked, this, &MainWindow::cancelCurrent);
    connect(renderWidget_, &RenderWidget::viewChanged, this, &MainWindow::onViewChanged);

    connect(engineCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::updateUiForEngine);
    updateUiForEngine();

    connect(resolutionCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
        const QSize size = resolutionCombo_->currentData().toSize();
        if (!size.isValid() || size.width() <= 0) {
            return;
        }

        const double oldWidth = std::max(1, params_.width);
        params_.width = size.width();
        params_.height = size.height();

        MandelbrotView view = renderWidget_->view();
        view.unitsPerPixel *= oldWidth / static_cast<double>(params_.width);
        renderWidget_->setView(view);
    });

    // Initial render
    startRender();
}

MainWindow::~MainWindow()
{
    if (workerThread_) {
        emit requestCancel();
        workerThread_->quit();
        workerThread_->wait(3000);
    }
}

void MainWindow::setBusy(bool busy)
{
    const EngineKind engine = static_cast<EngineKind>(engineCombo_->currentData().toInt());

    engineCombo_->setEnabled(!busy);
    threadsSpin_->setEnabled(!busy && engine != EngineKind::Serial);
    resolutionCombo_->setEnabled(!busy);
    iterationsSpin_->setEnabled(!busy);
    ompScheduleCombo_->setEnabled(!busy && engine == EngineKind::OpenMP);
    tileSizeSpin_->setEnabled(!busy && engine == EngineKind::ThreadPool);
    progressiveTilesCheck_->setEnabled(!busy && engine == EngineKind::ThreadPool);

    startButton_->setEnabled(!busy);
    benchmarkButton_->setEnabled(!busy);
    cancelButton_->setEnabled(busy);

    renderWidget_->setEnabled(!busy);
}

void MainWindow::updateUiForEngine()
{
    const EngineKind engine = static_cast<EngineKind>(engineCombo_->currentData().toInt());

    const bool threadControl = engine != EngineKind::Serial;
    threadsSpin_->setEnabled(threadControl);

    ompScheduleCombo_->setEnabled(engine == EngineKind::OpenMP);
    tileSizeSpin_->setEnabled(engine == EngineKind::ThreadPool);
    progressiveTilesCheck_->setEnabled(engine == EngineKind::ThreadPool);
}

QString MainWindow::currentContextKey() const
{
    const QSize size = resolutionCombo_->currentData().toSize();
    const MandelbrotView view = renderWidget_->view();
    const int iters = iterationsSpin_->value();

    return QStringLiteral("%1x%2|%3|%4|%5|%6")
        .arg(size.width())
        .arg(size.height())
        .arg(iters)
        .arg(view.centerX, 0, 'g', 16)
        .arg(view.centerY, 0, 'g', 16)
        .arg(view.unitsPerPixel, 0, 'g', 16);
}

QVector<int> MainWindow::makeThreadCounts(int maxThreads) const
{
    maxThreads = std::max(1, maxThreads);

    QVector<int> counts;
    for (int t = 1; t < maxThreads; t *= 2) {
        counts.push_back(t);
    }
    if (counts.isEmpty() || counts.back() != maxThreads) {
        counts.push_back(maxThreads);
    }

    std::sort(counts.begin(), counts.end());
    counts.erase(std::unique(counts.begin(), counts.end()), counts.end());
    return counts;
}

void MainWindow::startRender()
{
    const QSize size = resolutionCombo_->currentData().toSize();
    if (!size.isValid() || size.isEmpty()) {
        return;
    }

    emit requestCancel();

    params_.width = size.width();
    params_.height = size.height();
    params_.maxIterations = iterationsSpin_->value();

    RenderRequest request;
    request.engine = static_cast<EngineKind>(engineCombo_->currentData().toInt());
    request.params = params_;
    request.view = renderWidget_->view();
    request.threadCount = request.engine == EngineKind::Serial ? 1 : threadsSpin_->value();
    request.options.tileSize = tileSizeSpin_->value();
    request.options.progressiveTiles = progressiveTilesCheck_->isChecked();
    request.options.ompSchedule = static_cast<OpenMPScheduleKind>(ompScheduleCombo_->currentData().toInt());

    renderWidget_->endProgress();
    if (request.engine == EngineKind::ThreadPool && request.options.progressiveTiles) {
        renderWidget_->beginProgressiveImage(QSize(params_.width, params_.height));
    }

    timeLabel_->setText(tr("Running..."));
    speedupLabel_->setText(tr("-"));
    efficiencyLabel_->setText(tr("-"));
    statusLabel_->setText(tr("Rendering (%1)...").arg(engineKindDisplayName(request.engine)));
    if (progressBar_) {
        progressBar_->setVisible(true);
        progressBar_->setRange(0, 0); // busy indicator (flow)
        progressBar_->setValue(0);
        progressBar_->setFormat(tr("Rendering..."));
    }

    setBusy(true);
    emit requestRender(request);
}

void MainWindow::startBenchmark()
{
    const QSize size = resolutionCombo_->currentData().toSize();
    if (!size.isValid() || size.isEmpty()) {
        return;
    }

    emit requestCancel();
    renderWidget_->endProgress();

    params_.width = size.width();
    params_.height = size.height();
    params_.maxIterations = iterationsSpin_->value();

    BenchmarkRequest request;
    request.params = params_;
    request.view = renderWidget_->view();
    request.options.tileSize = tileSizeSpin_->value();
    request.options.ompSchedule = static_cast<OpenMPScheduleKind>(ompScheduleCombo_->currentData().toInt());
    request.fixedThreadCount = threadsSpin_->value();
    request.threadCounts = makeThreadCounts(request.fixedThreadCount);

    statusLabel_->setText(tr("Benchmark running..."));
    timeLabel_->setText(tr("-"));
    speedupLabel_->setText(tr("-"));
    efficiencyLabel_->setText(tr("-"));
    if (progressBar_) {
        const int totalRuns = 1 + request.threadCounts.size() * 2;
        progressBar_->setVisible(true);
        progressBar_->setRange(0, std::max(1, totalRuns));
        progressBar_->setValue(0);
        progressBar_->setFormat(tr("%p%"));
    }

    setBusy(true);
    emit requestBenchmark(request);
}

void MainWindow::cancelCurrent()
{
    statusLabel_->setText(tr("Cancel requested..."));
    emit requestCancel();
}

void MainWindow::onRenderFinished(const QImage &image, const RenderStats &stats)
{
    setBusy(false);
    if (progressBar_) {
        progressBar_->setVisible(false);
        progressBar_->setRange(0, 1);
        progressBar_->setValue(0);
    }

    renderWidget_->setImage(image);
    renderWidget_->endProgress();

    timeLabel_->setText(QString::number(stats.elapsedMs));
    statusLabel_->setText(tr("%1 finished in %2 ms").arg(engineKindDisplayName(stats.engine)).arg(stats.elapsedMs));

    const QString ctx = currentContextKey();
    if (stats.engine == EngineKind::Serial) {
        baselineContextKey_ = ctx;
        baselineMs_ = stats.elapsedMs;
        speedupLabel_->setText(tr("1.00"));
        efficiencyLabel_->setText(tr("1.00"));
        return;
    }

    if (!baselineContextKey_.isEmpty() && baselineContextKey_ == ctx && baselineMs_ > 0 && stats.threadCount > 0
        && stats.elapsedMs > 0) {
        const double speedup = static_cast<double>(baselineMs_) / static_cast<double>(stats.elapsedMs);
        const double efficiency = speedup / static_cast<double>(stats.threadCount);
        speedupLabel_->setText(QString::number(speedup, 'f', 2));
        efficiencyLabel_->setText(QString::number(efficiency, 'f', 2));
    } else {
        speedupLabel_->setText(tr("N/A (run Serial or Benchmark)"));
        efficiencyLabel_->setText(tr("N/A"));
    }
}

void MainWindow::onRenderCanceled()
{
    setBusy(false);
    if (progressBar_) {
        progressBar_->setVisible(false);
        progressBar_->setRange(0, 1);
        progressBar_->setValue(0);
    }
    renderWidget_->endProgress();
    statusLabel_->setText(tr("Canceled."));
    timeLabel_->setText(tr("-"));
}

void MainWindow::onBenchmarkProgress(const QString &label, int current, int total)
{
    statusLabel_->setText(tr("Benchmark: %1 (%2/%3)").arg(label).arg(current).arg(total));
    if (progressBar_) {
        progressBar_->setVisible(true);
        progressBar_->setRange(0, std::max(1, total));
        progressBar_->setValue(std::clamp(current, 0, std::max(1, total)));
        progressBar_->setFormat(tr("%p%"));
    }
}

void MainWindow::updateTimeChart(qint64 serialMs, qint64 openmpMs, qint64 threadPoolMs)
{
    timeBarSet_->remove(0, timeBarSet_->count());
    *timeBarSet_ << static_cast<qreal>(serialMs) << static_cast<qreal>(openmpMs) << static_cast<qreal>(threadPoolMs);

    const qreal maxMs = std::max({static_cast<qreal>(serialMs), static_cast<qreal>(openmpMs), static_cast<qreal>(threadPoolMs)});
    timeAxisY_->setRange(0, std::max<qreal>(1.0, maxMs * 1.1));
}

void MainWindow::updateSpeedupChart(const QVector<BenchmarkPoint> &points)
{
    openmpSeries_->clear();
    threadPoolSeries_->clear();

    int xMax = 1;
    double yMax = 1.0;

    for (const BenchmarkPoint &p : points) {
        xMax = std::max(xMax, p.threadCount);
        yMax = std::max(yMax, p.speedup);

        if (p.engine == EngineKind::OpenMP) {
            openmpSeries_->append(p.threadCount, p.speedup);
        } else if (p.engine == EngineKind::ThreadPool) {
            threadPoolSeries_->append(p.threadCount, p.speedup);
        }
    }

    speedupAxisX_->setRange(1, xMax);
    speedupAxisY_->setRange(0, std::max(1.2, yMax * 1.1));
}

void MainWindow::onBenchmarkFinished(const QVector<BenchmarkPoint> &points, qint64 baselineMs)
{
    setBusy(false);
    if (progressBar_) {
        progressBar_->setVisible(false);
        progressBar_->setRange(0, 1);
        progressBar_->setValue(0);
    }

    baselineContextKey_ = currentContextKey();
    baselineMs_ = baselineMs;

    const int fixedThreads = std::max(1, threadsSpin_->value());
    qint64 openmpMs = 0;
    qint64 threadPoolMs = 0;

    for (const BenchmarkPoint &p : points) {
        if (p.threadCount != fixedThreads) {
            continue;
        }
        if (p.engine == EngineKind::OpenMP) {
            openmpMs = p.elapsedMs;
        } else if (p.engine == EngineKind::ThreadPool) {
            threadPoolMs = p.elapsedMs;
        }
    }

    updateTimeChart(baselineMs, openmpMs, threadPoolMs);
    updateSpeedupChart(points);

    statusLabel_->setText(tr("Benchmark finished. Baseline: %1 ms").arg(baselineMs));

    const EngineKind engine = static_cast<EngineKind>(engineCombo_->currentData().toInt());
    if (engine == EngineKind::Serial) {
        timeLabel_->setText(QString::number(baselineMs));
        speedupLabel_->setText(tr("1.00"));
        efficiencyLabel_->setText(tr("1.00"));
        return;
    }

    const qint64 selectedMs = engine == EngineKind::OpenMP ? openmpMs : threadPoolMs;
    if (selectedMs > 0) {
        const double speedup = static_cast<double>(baselineMs) / static_cast<double>(selectedMs);
        const double efficiency = speedup / static_cast<double>(fixedThreads);
        timeLabel_->setText(QString::number(selectedMs));
        speedupLabel_->setText(QString::number(speedup, 'f', 2));
        efficiencyLabel_->setText(QString::number(efficiency, 'f', 2));
    } else {
        timeLabel_->setText(tr("-"));
        speedupLabel_->setText(tr("-"));
        efficiencyLabel_->setText(tr("-"));
    }
}

void MainWindow::onBenchmarkCanceled()
{
    setBusy(false);
    if (progressBar_) {
        progressBar_->setVisible(false);
        progressBar_->setRange(0, 1);
        progressBar_->setValue(0);
    }
    statusLabel_->setText(tr("Benchmark canceled."));
}

void MainWindow::onViewChanged(const MandelbrotView &view)
{
    Q_UNUSED(view);
    if (!cancelButton_->isEnabled()) {
        startRender();
    }
}
