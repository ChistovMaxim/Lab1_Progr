#include "Image.hpp"

#include <algorithm>
#include <stdexcept>

Image::Image(int width, int height, const Color& background) : width_(0), height_(0) {
    resize(width, height, background);
}

int Image::getWidth() const { return width_; }

int Image::getHeight() const { return height_; }

bool Image::isInside(int x, int y) const { return x >= 0 && x < width_ && y >= 0 && y < height_; }

Color& Image::getPixel(int x, int y) {
    if (!isInside(x, y)) {
        throw std::out_of_range("Координаты пикселя выходят за границы");
    }

    return pixels_[static_cast<std::size_t>(y) * width_ + x];
}

const Color& Image::getPixel(int x, int y) const {
    if (!isInside(x, y)) {
        throw std::out_of_range("Координаты пикселя выходят за границы");
    }

    return pixels_[static_cast<std::size_t>(y) * width_ + x];
}

void Image::clear(const Color& color) { std::fill(pixels_.begin(), pixels_.end(), color); }

void Image::resize(int width, int height, const Color& background) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Размеры изображения должны быть положительными");
    }

    const std::size_t w = static_cast<std::size_t>(width);
    const std::size_t h = static_cast<std::size_t>(height);

    if (w > pixels_.max_size() / h) {
        throw std::invalid_argument("Слишком большой размер изображения");
    }

    pixels_.assign(w * h, background);

    width_ = width;
    height_ = height;
}

Color* Image::data() { return pixels_.data(); }

const Color* Image::data() const { return pixels_.data(); }
