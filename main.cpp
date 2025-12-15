#include "mainwindow.h"
#include "theme.h"

#include <QApplication>
#include <QMetaType>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    theme::applyDarkTealTheme(a);

    qRegisterMetaType<EngineKind>("EngineKind");
    qRegisterMetaType<OpenMPScheduleKind>("OpenMPScheduleKind");
    qRegisterMetaType<ComputeOptions>("ComputeOptions");
    qRegisterMetaType<RenderRequest>("RenderRequest");
    qRegisterMetaType<RenderStats>("RenderStats");
    qRegisterMetaType<BenchmarkRequest>("BenchmarkRequest");
    qRegisterMetaType<BenchmarkPoint>("BenchmarkPoint");
    qRegisterMetaType<QVector<BenchmarkPoint>>("QVector<BenchmarkPoint>");

    MainWindow w;
    w.show();
    return a.exec();
}
