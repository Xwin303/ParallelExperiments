#include "mandelbrot.h"

#include <algorithm>
#include <cmath>

namespace mandelbrot
{
static inline int iteratePoint(double cx, double cy, int maxIterations)
{
    double zx = 0.0;
    double zy = 0.0;
    int iteration = 0;

    while (zx * zx + zy * zy <= 4.0 && iteration < maxIterations) {
        const double zxNew = zx * zx - zy * zy + cx;
        zy = 2.0 * zx * zy + cy;
        zx = zxNew;
        ++iteration;
    }

    return iteration;
}

QRgb colorFromIteration(int iteration, int maxIterations)
{
    if (iteration >= maxIterations) {
        return qRgb(0, 0, 0);
    }

    const double t = static_cast<double>(iteration) / static_cast<double>(maxIterations);
    const int r = static_cast<int>(9.0 * (1.0 - t) * t * t * t * 255.0);
    const int g = static_cast<int>(15.0 * (1.0 - t) * (1.0 - t) * t * t * 255.0);
    const int b = static_cast<int>(8.5 * (1.0 - t) * (1.0 - t) * (1.0 - t) * t * 255.0);
    return qRgb(std::clamp(r, 0, 255), std::clamp(g, 0, 255), std::clamp(b, 0, 255));
}

void renderRect(QRgb *buffer,
                int bytesPerLine,
                const MandelbrotParams &params,
                const MandelbrotView &view,
                const QRect &rect,
                const std::atomic_bool *cancel)
{
    if (!buffer || bytesPerLine <= 0) {
        return;
    }

    const int x0 = std::max(0, rect.x());
    const int y0 = std::max(0, rect.y());
    const int x1 = std::min(params.width, rect.x() + rect.width());
    const int y1 = std::min(params.height, rect.y() + rect.height());

    const double xStart = view.centerX - (params.width * 0.5) * view.unitsPerPixel;
    const double yStart = view.centerY - (params.height * 0.5) * view.unitsPerPixel;

    for (int y = y0; y < y1; ++y) {
        if (cancel && cancel->load(std::memory_order_relaxed)) {
            return;
        }

        auto *scan = reinterpret_cast<QRgb *>(reinterpret_cast<uchar *>(buffer) + y * bytesPerLine);
        const double cy = yStart + static_cast<double>(y) * view.unitsPerPixel;

        for (int x = x0; x < x1; ++x) {
            const double cx = xStart + static_cast<double>(x) * view.unitsPerPixel;
            const int iter = iteratePoint(cx, cy, params.maxIterations);
            scan[x] = colorFromIteration(iter, params.maxIterations);
        }
    }
}
} // namespace mandelbrot

