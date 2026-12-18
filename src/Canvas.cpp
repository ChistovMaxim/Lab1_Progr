#include "Canvas.hpp"

#include <cmath>
#include <stdexcept>

Canvas::Canvas(Image& image) : image_(image), penColor_(1.0f, 1.0f, 1.0f), antiAliasing_(true) {}

void Canvas::drawPixel(int x, int y, const Color& color) {
    if (!isInside(x, y)) {
        return;
    }

    Color& pixel = image_.getPixel(x, y);
    pixel = pixel.blend(color);
}

void Canvas::blendPixel(int x, int y, const Color& color, float coverage) {
    if (!isInside(x, y)) {
        return;
    }

    if (!std::isfinite(coverage) || coverage < 0.0f || coverage > 1.0f) {
        throw std::invalid_argument("Коэффициент покрытия должен быть [0, 1]");
    }

    if (!antiAliasing_) {
        coverage = coverage >= 0.5f ? 1.0f : 0.0f;
    }

    drawPixel(x, y, color.withAlpha(color.alpha() * coverage));
}

const Color& Canvas::getPixel(int x, int y) const { return image_.getPixel(x, y); }

void Canvas::clear(const Color& color) { image_.clear(color); }
