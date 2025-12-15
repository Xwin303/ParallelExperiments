#include "renderwidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>

RenderWidget::RenderWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(320, 240);
    setMouseTracking(true);

    viewChangedTimer_.setSingleShot(true);
    viewChangedTimer_.setInterval(150);
    connect(&viewChangedTimer_, &QTimer::timeout, this, [this]() { emit viewChanged(view_); });
}

void RenderWidget::setView(const MandelbrotView &view)
{
    view_ = view;
    update();
}

MandelbrotView RenderWidget::view() const
{
    return view_;
}

void RenderWidget::setImage(const QImage &image)
{
    image_ = image;
    progressiveImage_ = QImage();
    activeTiles_.clear();
    finishedTiles_.clear();
    update();
}

void RenderWidget::clearImage()
{
    image_ = QImage();
    progressiveImage_ = QImage();
    activeTiles_.clear();
    finishedTiles_.clear();
    update();
}

void RenderWidget::beginProgressiveImage(const QSize &size)
{
    progressiveImage_ = QImage(size, QImage::Format_RGB32);
    progressiveImage_.fill(Qt::black);
    activeTiles_.clear();
    finishedTiles_.clear();
    update();
}

void RenderWidget::endProgress()
{
    progressiveImage_ = QImage();
    activeTiles_.clear();
    finishedTiles_.clear();
    update();
}

void RenderWidget::onTileStarted(const QRect &rect)
{
    if (!activeTiles_.contains(rect)) {
        activeTiles_.push_back(rect);
    }
    update();
}

void RenderWidget::onTileFinished(const QRect &rect)
{
    const int idx = activeTiles_.indexOf(rect);
    if (idx >= 0) {
        activeTiles_.removeAt(idx);
    }
    if (!finishedTiles_.contains(rect)) {
        finishedTiles_.push_back(rect);
    }
    update();
}

void RenderWidget::onTileImageReady(const QRect &rect, const QImage &tile)
{
    if (progressiveImage_.isNull() || tile.isNull()) {
        return;
    }

    if (tile.size() != rect.size()) {
        return;
    }

    QPainter p(&progressiveImage_);
    p.drawImage(rect.topLeft(), tile);
    update();
}

QRect RenderWidget::targetRectForImage(const QSize &imageSize) const
{
    if (imageSize.isEmpty()) {
        return rect();
    }

    QSize fitted = imageSize;
    fitted.scale(size(), Qt::KeepAspectRatio);

    QRect r(QPoint(0, 0), fitted);
    r.moveCenter(rect().center());
    return r;
}

QPointF RenderWidget::widgetPosToImagePixel(const QPointF &pos) const
{
    const QImage &img = progressiveImage_.isNull() ? image_ : progressiveImage_;
    if (img.isNull()) {
        return QPointF(-1, -1);
    }

    const QRect target = targetRectForImage(img.size());
    if (target.width() <= 0 || target.height() <= 0) {
        return QPointF(-1, -1);
    }

    const double x = (pos.x() - target.x()) * static_cast<double>(img.width())
        / static_cast<double>(target.width());
    const double y = (pos.y() - target.y()) * static_cast<double>(img.height())
        / static_cast<double>(target.height());

    return QPointF(std::clamp(x, 0.0, static_cast<double>(img.width() - 1)),
                   std::clamp(y, 0.0, static_cast<double>(img.height() - 1)));
}

void RenderWidget::scheduleViewChanged()
{
    viewChangedTimer_.start();
}

void RenderWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter p(this);
    p.fillRect(rect(), QColor(QStringLiteral("#121212")));
    p.setRenderHint(QPainter::Antialiasing, false);

    p.setPen(QPen(QColor(QStringLiteral("#2A2A2A")), 1));
    p.drawRect(rect().adjusted(0, 0, -1, -1));

    const QImage &img = progressiveImage_.isNull() ? image_ : progressiveImage_;
    if (!img.isNull()) {
        QRect target = targetRectForImage(img.size());
        if (dragging_) {
            target.translate(dragOffset_);
        }

        p.drawImage(target, img);

        if (!activeTiles_.isEmpty()) {
            const double sx = static_cast<double>(target.width()) / static_cast<double>(img.width());
            const double sy = static_cast<double>(target.height()) / static_cast<double>(img.height());

            p.setBrush(Qt::NoBrush);
            QColor warn(QStringLiteral("#CF6679"));
            warn.setAlpha(200);
            p.setPen(QPen(warn, 1));
            for (const QRect &tile : activeTiles_) {
                const QRectF r(target.x() + tile.x() * sx,
                               target.y() + tile.y() * sy,
                               tile.width() * sx,
                               tile.height() * sy);
                p.drawRect(r);
            }
        }
    } else {
        p.setPen(QColor(200, 200, 200));
        p.drawText(rect(), Qt::AlignCenter, tr("No image yet."));
    }

    p.setPen(QColor(230, 230, 230, 230));
    const QString hud = tr("Center: (%1, %2)  Units/px: %3")
                            .arg(view_.centerX, 0, 'g', 12)
                            .arg(view_.centerY, 0, 'g', 12)
                            .arg(view_.unitsPerPixel, 0, 'g', 12);
    p.drawText(QRect(8, 8, width() - 16, 20), Qt::AlignLeft | Qt::AlignVCenter, hud);
}

void RenderWidget::wheelEvent(QWheelEvent *event)
{
    const QImage &img = progressiveImage_.isNull() ? image_ : progressiveImage_;
    if (img.isNull()) {
        event->ignore();
        return;
    }

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const QPointF pos = event->position();
#else
    const QPointF pos = event->posF();
#endif

    const QPointF imagePixel = widgetPosToImagePixel(pos);
    if (imagePixel.x() < 0) {
        event->ignore();
        return;
    }

    const double steps = static_cast<double>(event->angleDelta().y()) / 120.0;
    if (steps == 0.0) {
        event->ignore();
        return;
    }

    const double factor = std::pow(0.8, steps);
    const double newUnitsPerPixel = std::clamp(view_.unitsPerPixel * factor, 1e-18, 1.0);

    const double cx = view_.centerX + (imagePixel.x() - (img.width() * 0.5)) * view_.unitsPerPixel;
    const double cy = view_.centerY + (imagePixel.y() - (img.height() * 0.5)) * view_.unitsPerPixel;

    view_.centerX = cx - (imagePixel.x() - (img.width() * 0.5)) * newUnitsPerPixel;
    view_.centerY = cy - (imagePixel.y() - (img.height() * 0.5)) * newUnitsPerPixel;
    view_.unitsPerPixel = newUnitsPerPixel;

    scheduleViewChanged();
    update();
    event->accept();
}

void RenderWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragging_ = true;
        dragStartPos_ = event->pos();
        dragOffset_ = QPoint(0, 0);
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }
    QWidget::mousePressEvent(event);
}

void RenderWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (dragging_) {
        dragOffset_ = event->pos() - dragStartPos_;
        update();
        event->accept();
        return;
    }
    QWidget::mouseMoveEvent(event);
}

void RenderWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (dragging_ && event->button() == Qt::LeftButton) {
        const QImage &img = progressiveImage_.isNull() ? image_ : progressiveImage_;
        const QRect target = targetRectForImage(img.size());
        dragging_ = false;
        setCursor(Qt::ArrowCursor);

        if (!img.isNull() && target.width() > 0 && target.height() > 0) {
            const double dxPixels = dragOffset_.x() * static_cast<double>(img.width())
                / static_cast<double>(target.width());
            const double dyPixels = dragOffset_.y() * static_cast<double>(img.height())
                / static_cast<double>(target.height());

            view_.centerX -= dxPixels * view_.unitsPerPixel;
            view_.centerY -= dyPixels * view_.unitsPerPixel;
            scheduleViewChanged();
        }

        dragOffset_ = QPoint(0, 0);
        update();
        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}
