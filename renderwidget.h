#pragma once

#include "mandelbrot.h"

#include <QImage>
#include <QVector>
#include <QTimer>
#include <QWidget>

class RenderWidget final : public QWidget
{
    Q_OBJECT

public:
    explicit RenderWidget(QWidget *parent = nullptr);

    void setView(const MandelbrotView &view);
    MandelbrotView view() const;

    void setImage(const QImage &image);
    void clearImage();

    void beginProgressiveImage(const QSize &size);
    void endProgress();

public slots:
    void onTileStarted(const QRect &rect);
    void onTileFinished(const QRect &rect);
    void onTileImageReady(const QRect &rect, const QImage &tile);

signals:
    void viewChanged(const MandelbrotView &view);

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QRect targetRectForImage(const QSize &imageSize) const;
    QPointF widgetPosToImagePixel(const QPointF &pos) const;
    void scheduleViewChanged();

    MandelbrotView view_;

    QImage image_;
    QImage progressiveImage_;

    bool dragging_ = false;
    QPoint dragStartPos_;
    QPoint dragOffset_;

    QVector<QRect> activeTiles_;
    QVector<QRect> finishedTiles_;

    QTimer viewChangedTimer_;
};
