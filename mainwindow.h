#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "computeengine.h"
#include "computeworker.h"
#include "mandelbrot.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
class QCheckBox;
class QComboBox;
class QLabel;
class QPushButton;
class QProgressBar;
class QSpinBox;
class QThread;
class QBarSet;
class QBarSeries;
class QChart;
class QChartView;
class QLineSeries;
class QValueAxis;
QT_END_NAMESPACE

class RenderWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void requestRender(const RenderRequest &request);
    void requestBenchmark(const BenchmarkRequest &request);
    void requestCancel();

private slots:
    void startRender();
    void startBenchmark();
    void cancelCurrent();

    void onRenderFinished(const QImage &image, const RenderStats &stats);
    void onRenderCanceled();

    void onBenchmarkProgress(const QString &label, int current, int total);
    void onBenchmarkFinished(const QVector<BenchmarkPoint> &points, qint64 baselineMs);
    void onBenchmarkCanceled();

    void onViewChanged(const MandelbrotView &view);
    void updateUiForEngine();

private:
    QString currentContextKey() const;
    QVector<int> makeThreadCounts(int maxThreads) const;

    void setBusy(bool busy);
    void updateTimeChart(qint64 serialMs, qint64 openmpMs, qint64 threadPoolMs);
    void updateSpeedupChart(const QVector<BenchmarkPoint> &points);

    RenderWidget *renderWidget_ = nullptr;

    QComboBox *engineCombo_ = nullptr;
    QSpinBox *threadsSpin_ = nullptr;
    QComboBox *resolutionCombo_ = nullptr;
    QSpinBox *iterationsSpin_ = nullptr;
    QComboBox *ompScheduleCombo_ = nullptr;
    QSpinBox *tileSizeSpin_ = nullptr;
    QCheckBox *progressiveTilesCheck_ = nullptr;

    QPushButton *startButton_ = nullptr;
    QPushButton *benchmarkButton_ = nullptr;
    QPushButton *cancelButton_ = nullptr;
    QProgressBar *progressBar_ = nullptr;

    QLabel *timeLabel_ = nullptr;
    QLabel *speedupLabel_ = nullptr;
    QLabel *efficiencyLabel_ = nullptr;
    QLabel *statusLabel_ = nullptr;

    QChartView *timeChartView_ = nullptr;
    QChartView *speedupChartView_ = nullptr;
    QChart *timeChart_ = nullptr;
    QBarSeries *timeBarSeries_ = nullptr;
    QBarSet *timeBarSet_ = nullptr;
    QValueAxis *timeAxisY_ = nullptr;

    QChart *speedupChart_ = nullptr;
    QLineSeries *openmpSeries_ = nullptr;
    QLineSeries *threadPoolSeries_ = nullptr;
    QValueAxis *speedupAxisX_ = nullptr;
    QValueAxis *speedupAxisY_ = nullptr;

    MandelbrotParams params_;

    QString baselineContextKey_;
    qint64 baselineMs_ = 0;

    QThread *workerThread_ = nullptr;
    ComputeWorker *worker_ = nullptr;
};
#endif // MAINWINDOW_H
