#include "TruchetTiles.hpp"
#include "Canvas.hpp"
#include "Shapes.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {

void drawArc(Canvas& canvas, int cx, int cy, double radius, int sx, int sy, const Color& color) {

    const int limit = static_cast<int>(std::ceil(radius));

    for (int x = 0; x <= limit; ++x) {
        if (x > radius) {
            break;
        }

        const double y = std::sqrt(std::max(0.0, radius * radius - static_cast<double>(x) * x));
        const int base = static_cast<int>(std::floor(y));
        const float fraction = static_cast<float>(y - base);
        canvas.blendPixel(cx + sx * x, cy + sy * base, color, 1.0f - fraction);
        canvas.blendPixel(cx + sx * x, cy + sy * (base + 1), color, fraction);
    }

    for (int y = 0; y <= limit; ++y) {
        if (y > radius) {
            break;
        }

        const double x = std::sqrt(std::max(0.0, radius * radius - static_cast<double>(y) * y));
        const int base = static_cast<int>(std::floor(x));
        const float fraction = static_cast<float>(x - base);
        canvas.blendPixel(cx + sx * base, cy + sy * y, color, 1.0f - fraction);
        canvas.blendPixel(cx + sx * (base + 1), cy + sy * y, color, fraction);
    }
}

} 

TruchetTiles::TruchetTiles(int columns, int rows, const Color& firstColor, const Color& secondColor,
                           const Color& patternColor, int margin, TruchetMode mode)
    : columns_(columns), rows_(rows), firstColor_(firstColor), secondColor_(secondColor),
      patternColor_(patternColor), margin_(margin), mode_(mode) {
    if (columns <= 0 || rows <= 0 || margin < 0) {
        throw std::invalid_argument(
            "Число клеток должно быть положительным, а отступ неотрицательным");
    }

    if (mode != TruchetMode::Chessboard && mode != TruchetMode::Diagonal &&
        mode != TruchetMode::Arcs) {
        throw std::invalid_argument("Неизвестный режим узора Трюше");
    }
}

void TruchetTiles::draw(Canvas& canvas) const {
    long long width = canvas.getWidth() - 2LL * margin_;
    long long height = canvas.getHeight() - 2LL * margin_;
    if (width < columns_ || height < rows_) {
        throw std::invalid_argument("Клетки не помещаются на холсте с заданными отступами");
    }

    if (mode_ == TruchetMode::Arcs) {
        const long long side = std::min(width / columns_, height / rows_);
        width = side * columns_;
        height = side * rows_;
    }
    const int left = static_cast<int>((canvas.getWidth() - width) / 2);
    const int top = static_cast<int>((canvas.getHeight() - height) / 2);

    const int passes = mode_ == TruchetMode::Chessboard ? 1 : 2;
    for (int pass = 0; pass < passes; ++pass) {
        for (int j = 0; j < rows_; ++j) {
            const int y0 = top + static_cast<int>(j * height / rows_);
            const int y1 = top + static_cast<int>((j + 1) * height / rows_);
            for (int i = 0; i < columns_; ++i) {
                const int x0 = left + static_cast<int>(i * width / columns_);
                const int x1 = left + static_cast<int>((i + 1) * width / columns_);

                if (pass == 0) {
                    const int cellWidth = x1 - x0;
                    const int cellHeight = y1 - y0;

                    const int centerX = x0 + cellWidth / 2;
                    const int centerY = y0 + cellHeight / 2;

                    Color color = firstColor_;

                    if ((1LL * i + j) % 2 != 0) {
                        color = secondColor_;
                    }

                    Rectangle cell(centerX, centerY,
                                cellWidth, cellHeight,
                                color, color, 1, true);

                    cell.draw(canvas);
                    continue;
                }

                const bool alternate = (1LL * i * j) % 2 != 0;

                if (mode_ == TruchetMode::Diagonal) {
                    int startX = x0;
                    int endX = x1 - 1;

                    if (alternate) {
                        startX = x1 - 1;
                        endX = x0;
                    }

                    int thickness = std::min(x1 - x0, y1 - y0) / 12;

                    if (thickness < 1) {
                        thickness = 1;
                    }

                    LineSegment line(startX, y0, endX, y1 - 1,
                                    patternColor_,
                                    LineAlgorithm::Bresenham,
                                    thickness);

                    line.draw(canvas);
                } else {
                    const double radius = (x1 - x0) / 2.0;
                    if (alternate) {
                        drawArc(canvas, x1, y0, radius, -1, 1, patternColor_);
                        drawArc(canvas, x0, y1, radius, 1, -1, patternColor_);
                    } else {
                        drawArc(canvas, x0, y0, radius, 1, 1, patternColor_);
                        drawArc(canvas, x1, y1, radius, -1, -1, patternColor_);
                    }
                }
            }
        }
    }
}
