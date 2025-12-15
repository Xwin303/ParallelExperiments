#pragma once

#include <QRect>
#include <QtGui/qrgb.h>

#include <atomic>

struct MandelbrotView
{
    double centerX = -0.5;
    double centerY = 0.0;
    double unitsPerPixel = 3.5 / 800.0;
};

struct MandelbrotParams
{
    int width = 800;
    int height = 600;
    int maxIterations = 500;
};

namespace mandelbrot
{
QRgb colorFromIteration(int iteration, int maxIterations);

void renderRect(QRgb *buffer,
                int bytesPerLine,
                const MandelbrotParams &params,
                const MandelbrotView &view,
                const QRect &rect,
                const std::atomic_bool *cancel = nullptr);
} // namespace mandelbrot
