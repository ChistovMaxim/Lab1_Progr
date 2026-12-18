#include "Shapes.hpp"
#include "Canvas.hpp"

#include <cmath>
#include <utility>
#include <algorithm>
#include <stdexcept>

Rectangle::Rectangle(int cx, int cy, int width, int height, const Color& outlineColor,
                     const Color& fillColor, int thickness, bool filled)
    : cx_(cx), cy_(cy), width_(width), height_(height), outlineColor_(outlineColor),
      fillColor_(fillColor), thickness_(thickness), filled_(filled) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Размеры прямоугольника должны быть положительными");
    }

    if (thickness <= 0) {
        throw std::invalid_argument("Толщина контура должна быть положительной");
    }
}

void Rectangle::draw(Canvas& canvas) const {
    const long long left = static_cast<long long>(cx_) - width_ / 2;

    const long long top = static_cast<long long>(cy_) - height_ / 2;

    const long long right = left + width_;
    const long long bottom = top + height_;

    const long long startX = std::max(0LL, left);
    const long long startY = std::max(0LL, top);

    const long long endX = std::min<long long>(canvas.getWidth(), right);

    const long long endY = std::min<long long>(canvas.getHeight(), bottom);

    for (long long y = startY; y < endY; ++y) {
        for (long long x = startX; x < endX; ++x) {

            const bool isBorder = x < left + thickness_ || x >= right - thickness_ ||
                                  y < top + thickness_ || y >= bottom - thickness_;

            if (isBorder) {
                canvas.drawPixel(static_cast<int>(x), static_cast<int>(y), outlineColor_);
            } else if (filled_) {
                canvas.drawPixel(static_cast<int>(x), static_cast<int>(y), fillColor_);
            }
        }
    }
}

NestedSquares::NestedSquares(int cx, int cy, int side, int count, int step, const Color& startColor,
                             const Color& endColor)
    : cx_(cx), cy_(cy), side_(side), count_(count), step_(step), startColor_(startColor),
      endColor_(endColor) {
    if (side <= 0 || count <= 0 || step <= 0) {
        throw std::invalid_argument("Сторона, количество и шаг должны быть положительными");
    }
}

void NestedSquares::draw(Canvas& canvas) const {
    for (int i = 0; i < count_; ++i) {
        const long long currentSide = side_ - 2LL * i * step_;

        if (currentSide <= 0) {
            break;
        }

        const float t = count_ > 1 ? static_cast<float>(i) / (count_ - 1) : 0.0f;

        const Color color = startColor_.lerp(endColor_, t);

        const int size = static_cast<int>(currentSide);

        Rectangle square(cx_, cy_, size, size, color, color, 1, true);

        square.draw(canvas);
    }
}

LineSegment::LineSegment(int x0, int y0, int x1, int y1, const Color& color,
                         LineAlgorithm algorithm, int thickness)
    : x0_(x0), y0_(y0), x1_(x1), y1_(y1), color_(color), thickness_(thickness),
      algorithm_(algorithm) {
    if (thickness <= 0) {
        throw std::invalid_argument("Толщина линии должна быть положительной");
    }
}

void LineSegment::draw(Canvas& canvas) const {
    switch (algorithm_) {
        case LineAlgorithm::Wu:
            drawWu(canvas);
            break;

        case LineAlgorithm::Bresenham:
            drawBresenham(canvas);
            break;

        default:
            throw std::invalid_argument("Неизвестный алгоритм рисования линии");
    }
}

void LineSegment::drawWu(Canvas& canvas) const {
    long long x0 = x0_;
    long long y0 = y0_;
    long long x1 = x1_;
    long long y1 = y1_;

    if (x0 == x1 && y0 == y1) {
        canvas.drawPixel(x0_, y0_, color_);
        return;
    }

    const bool steep = std::abs(y1 - y0) > std::abs(x1 - x0);

    if (steep) {
        std::swap(x0, y0);
        std::swap(x1, y1);
    }

    if (x0 > x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }

    const double dx = x1 - x0;
    const double dy = y1 - y0;

    const double gradient = dy / dx;

    const int limit = steep ? canvas.getHeight() : canvas.getWidth();

    const int secondaryLimit = steep ? canvas.getWidth() : canvas.getHeight();

    const long long startX = std::max(0LL, x0);

    const long long endX = std::min(x1, static_cast<long long>(limit) - 1);

    for (long long x = startX; x <= endX; ++x) {
        const double y = y0 + gradient * (x - x0);

        if (y <= -1.0 || y >= secondaryLimit) {
            continue;
        }

        const int baseY = static_cast<int>(std::floor(y));

        const float fraction = static_cast<float>(y - std::floor(y));

        const int currentX = static_cast<int>(x);

        if (steep) {
            canvas.blendPixel(baseY, currentX, color_, 1.0f - fraction);

            canvas.blendPixel(baseY + 1, currentX, color_, fraction);
        } else {
            canvas.blendPixel(currentX, baseY, color_, 1.0f - fraction);

            canvas.blendPixel(currentX, baseY + 1, color_, fraction);
        }
    }
}

void LineSegment::drawBresenham(Canvas& canvas) const {
    long long x0 = x0_;
    long long y0 = y0_;
    long long x1 = x1_;
    long long y1 = y1_;

    if (x0 == x1 && y0 == y1) {
        Rectangle(x0_, y0_, thickness_, thickness_, color_, color_, 1, true).draw(canvas);
        return;
    }

    const bool steep = std::abs(y1 - y0) > std::abs(x1 - x0);
    if (steep) {
        std::swap(x0, y0);
        std::swap(x1, y1);
    }
    const int width = steep ? canvas.getHeight() : canvas.getWidth();
    const int height = steep ? canvas.getWidth() : canvas.getHeight();

    const long long vx = x1 - x0;
    const long long vy = y1 - y0;
    const double normalY = std::abs(vx) / std::hypot(vx, vy);
    const double radius = thickness_ / (2 * normalY);

    if (std::max(x0, x1) < 0 || std::min(x0, x1) >= width) {
        return;
    }
    const long long startX = x0;
    const long long startY = y0;
    x0 = std::clamp(x0, 0LL, width - 1LL);
    x1 = std::clamp(x1, 0LL, width - 1LL);

    const long double shift0 = x0 - startX;
    const long double shift1 = x1 - startX;

    y0 = std::llround(startY + shift0 * vy / vx);
    y1 = std::llround(startY + shift1 * vy / vx);

    const long long dx = std::abs(x1 - x0);
    const long long dy = std::abs(y1 - y0);
    const int sx = x0 < x1 ? 1 : -1;
    const int sy = y0 < y1 ? 1 : -1;
    long long error = dx - dy;

    while (true) {
        long long first = static_cast<long long>(std::ceil(y0 - radius));
        long long end = static_cast<long long>(std::ceil(y0 + radius));

        if (first < 0) {
            first = 0;
        }

        if (end > height) {
            end = height;
        }

        for (long long y = first; y < end; ++y) {
            if (steep) {
                canvas.drawPixel(static_cast<int>(y), static_cast<int>(x0), color_);
            } else {
                canvas.drawPixel(static_cast<int>(x0), static_cast<int>(y), color_);
            }
        }

        if (x0 == x1 && y0 == y1) {
            break;
        }

        const long long error2 = 2 * error;

        if (error2 > -dy) {
            error -= dy;
            x0 += sx;
        }

        if (error2 < dx) {
            error += dx;
            y0 += sy;
        }
    }
}

Polygon::Polygon(const std::vector<Point>& vertices, const Color& color, int thickness)
    : vertices_(vertices), color_(color), thickness_(thickness) {
    if (vertices_.size() < 3) {
        throw std::invalid_argument("Многоугольник должен иметь минимум три вершины");
    }

    if (thickness_ <= 0) {
        throw std::invalid_argument("Толщина контура должна быть положительной");
    }
}

void Polygon::draw(Canvas& canvas) const {
    for (std::size_t i = 0; i < vertices_.size(); ++i) {
        const Point& current = vertices_[i];

        const Point& next = vertices_[(i + 1) % vertices_.size()];

        LineSegment edge(current.x, current.y, next.x, next.y, color_, LineAlgorithm::Bresenham,
                         thickness_);

        edge.draw(canvas);
    }
}
