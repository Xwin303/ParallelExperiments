#include "theme.h"

#include <QPalette>
#include <QStyleFactory>

namespace
{
constexpr auto kBg = "#121212";
constexpr auto kPanel = "#1E1E1E";
constexpr auto kPrimary = "#03DAC6";
constexpr auto kWarning = "#CF6679";
constexpr auto kText = "#FFFFFF";
constexpr auto kBorder = "#2A2A2A";
} // namespace

void theme::applyDarkTealTheme(QApplication &app)
{
    if (QStyleFactory::keys().contains(QStringLiteral("Fusion"))) {
        app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    }

    QPalette pal;
    pal.setColor(QPalette::Window, QColor(kBg));
    pal.setColor(QPalette::WindowText, QColor(kText));
    pal.setColor(QPalette::Base, QColor(kBg));
    pal.setColor(QPalette::AlternateBase, QColor(kPanel));
    pal.setColor(QPalette::ToolTipBase, QColor(kPanel));
    pal.setColor(QPalette::ToolTipText, QColor(kText));
    pal.setColor(QPalette::Text, QColor(kText));
    pal.setColor(QPalette::Button, QColor(kPanel));
    pal.setColor(QPalette::ButtonText, QColor(kText));
    pal.setColor(QPalette::BrightText, QColor(kText));
    pal.setColor(QPalette::Highlight, QColor(kPrimary));
    pal.setColor(QPalette::HighlightedText, QColor(kBg));
    pal.setColor(QPalette::Link, QColor(kPrimary));
    pal.setColor(QPalette::LinkVisited, QColor(kPrimary));
    app.setPalette(pal);

    const QString qss = QStringLiteral(R"(
QWidget {
    color: %5;
    background-color: %1;
}

QSplitter::handle {
    background: %2;
}

QGroupBox {
    background-color: %2;
    border: 1px solid %6;
    border-radius: 10px;
    margin-top: 14px;
    padding: 10px;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 12px;
    padding: 0 8px;
    color: %3;
}

QLabel {
    background: transparent;
}

QPushButton {
    background-color: #242424;
    border: 1px solid %6;
    border-radius: 10px;
    padding: 8px 12px;
}
QPushButton:hover {
    border-color: %3;
    background-color: #2A2A2A;
}
QPushButton:pressed {
    background-color: #1C1C1C;
}
QPushButton:disabled {
    color: #707070;
    border-color: %6;
    background-color: #1A1A1A;
}
QPushButton[accent="true"] {
    border-color: %3;
}
QPushButton[danger="true"] {
    border-color: %4;
}
QPushButton[danger="true"]:hover {
    background-color: rgba(207, 102, 121, 0.12);
}

QComboBox, QSpinBox {
    background-color: %1;
    border: 1px solid %6;
    border-radius: 8px;
    padding: 6px 10px;
    selection-background-color: %3;
}
QComboBox:disabled, QSpinBox:disabled {
    color: #707070;
    background-color: #161616;
    border-color: #222222;
}
QComboBox {
    padding-right: 34px;
    min-height: 30px;
}
QComboBox:hover, QSpinBox:hover {
    border-color: %3;
}
QComboBox:focus, QSpinBox:focus {
    border-color: %3;
}
QComboBox::drop-down {
    subcontrol-origin: padding;
    subcontrol-position: top right;
    width: 28px;
    border-left: 1px solid %6;
    background-color: #242424;
    border-top-right-radius: 8px;
    border-bottom-right-radius: 8px;
}
QComboBox::drop-down:disabled {
    background-color: #161616;
    border-left-color: #222222;
}
QComboBox::down-arrow {
    image: url(:/icons/chevron-down.xpm);
    width: 12px;
    height: 12px;
}
QCheckBox:disabled {
    color: #707070;
}
QAbstractItemView {
    background-color: %2;
    border: 1px solid %6;
    selection-background-color: rgba(3, 218, 198, 0.25);
    selection-color: %5;
}

QTabWidget::pane {
    border: 1px solid %6;
    border-radius: 10px;
    background-color: %2;
    top: -1px;
}
QTabBar::tab {
    background-color: %2;
    border: 1px solid %6;
    padding: 8px 12px;
    border-top-left-radius: 10px;
    border-top-right-radius: 10px;
    margin-right: 4px;
}
QTabBar::tab:hover {
    border-color: %3;
}
QTabBar::tab:selected {
    color: %3;
    border-color: %3;
}

QScrollArea {
    border: none;
    background: transparent;
}
QScrollBar:vertical {
    background: transparent;
    width: 10px;
    margin: 2px;
}
QScrollBar::handle:vertical {
    background: #2A2A2A;
    border-radius: 5px;
    min-height: 24px;
}
QScrollBar::handle:vertical:hover {
    background: %3;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
    height: 0px;
}

QChartView {
    background-color: %2;
    border: 1px solid %6;
    border-radius: 10px;
}

QProgressBar {
    background-color: %2;
    border: 1px solid %6;
    border-radius: 10px;
    padding: 2px;
    text-align: center;
}
QProgressBar::chunk {
    border-radius: 8px;
    background: qlineargradient(x1: 0, y1: 0, x2: 1, y2: 0,
                                stop: 0 rgba(3, 218, 198, 0.10),
                                stop: 0.5 rgba(3, 218, 198, 1.0),
                                stop: 1 rgba(3, 218, 198, 0.10));
}

QToolTip {
    color: %5;
    background-color: %2;
    border: 1px solid %6;
}
)");

    app.setStyleSheet(qss.arg(QString::fromLatin1(kBg))
                          .arg(QString::fromLatin1(kPanel))
                          .arg(QString::fromLatin1(kPrimary))
                          .arg(QString::fromLatin1(kWarning))
                          .arg(QString::fromLatin1(kText))
                          .arg(QString::fromLatin1(kBorder)));
}
