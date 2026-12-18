#include "FloodFill.hpp"
#include "Canvas.hpp"

#include <cmath>
#include <stack>
#include <stdexcept>
#include <vector>

void FloodFill::fill(Canvas& canvas, Point seed, const Color& color, float tolerance) {
    if (!std::isfinite(tolerance) || tolerance < 0.0f) {
        throw std::invalid_argument("Допуск сравнения цветов должен быть >= 0");
    }

    if (!canvas.isInside(seed.x, seed.y)) {
        throw std::out_of_range("Начальная точка заливки выходит за границы ");
    }

    const Color target = canvas.getPixel(seed.x, seed.y);
    const std::size_t width = static_cast<std::size_t>(canvas.getWidth());
    const std::size_t height = static_cast<std::size_t>(canvas.getHeight());
    std::vector<bool> visited(width * height, false);
    std::stack<Point> points;

    points.push(seed);
    visited[static_cast<std::size_t>(seed.y) * width + seed.x] = true;

    while (!points.empty()) {
        const Point current = points.top();
        points.pop();

        const Color& pixel = canvas.getPixel(current.x, current.y);
        const double dr = pixel.red() - target.red();
        const double dg = pixel.green() - target.green();
        const double db = pixel.blue() - target.blue();
        const double distance = std::sqrt(dr * dr + dg * dg + db * db);

        if (distance > tolerance) {
            continue;
        }

        canvas.drawPixel(current.x, current.y, color);

        const Point neighbors[] = {{current.x - 1, current.y},
                                   {current.x + 1, current.y},
                                   {current.x, current.y - 1},
                                   {current.x, current.y + 1}};

        for (const Point& next : neighbors) {
            if (!canvas.isInside(next.x, next.y)) {
                continue;
            }

            const std::size_t index = static_cast<std::size_t>(next.y) * width + next.x;

            if (!visited[index]) {
                visited[index] = true;
                points.push(next);
            }
        }
    }
}
