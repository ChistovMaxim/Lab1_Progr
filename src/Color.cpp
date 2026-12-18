#include "Color.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

Color::Color(float red, float green, float blue, float alpha)
    : r_(red), g_(green), b_(blue), a_(alpha) {
    for (float channel : {red, green, blue, alpha}) {
        if (!std::isfinite(channel) || channel < 0 || channel > 1) {
            throw std::invalid_argument("Цвет должен быть от 0 до 1");
        }
    }
}

Color Color::withAlpha(float alpha) const { return Color(r_, g_, b_, alpha); }

Color Color::from_bytes(std::uint8_t red, std::uint8_t green, std::uint8_t blue,
                        std::uint8_t alpha) {
    return Color(red / 255.0f, green / 255.0f, blue / 255.0f, alpha / 255.0f);
}

float Color::brightness() const { return 0.299f * r_ + 0.587f * g_ + 0.114f * b_; }

std::uint8_t Color::to_grayscale() const {
    float value = brightness() * 255.0f;

    return static_cast<std::uint8_t>(std::round(value));
}

Color Color::lerp(const Color& target, float t) const {
    if (!std::isfinite(t) || t < 0.0f || t > 1.0f) {
        throw std::invalid_argument("Коэффициент интерполяции должен быть [0, 1]");
    }

    return (*this) * (1.0f - t) + target * t;
}

Color Color::blend(const Color& src) const {
    float outAlpha = src.a_ + a_ * (1.0f - src.a_);

    if (outAlpha == 0.0f) {
        return Color(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return Color((src.r_ * src.a_ + r_ * a_ * (1.0f - src.a_)) / outAlpha,
                 (src.g_ * src.a_ + g_ * a_ * (1.0f - src.a_)) / outAlpha,
                 (src.b_ * src.a_ + b_ * a_ * (1.0f - src.a_)) / outAlpha, outAlpha);
}

Color Color::operator+(const Color& other) const {
    return Color(std::clamp(r_ + other.r_, 0.0f, 1.0f), std::clamp(g_ + other.g_, 0.0f, 1.0f),
                 std::clamp(b_ + other.b_, 0.0f, 1.0f), std::clamp(a_ + other.a_, 0.0f, 1.0f));
}

Color Color::operator*(float value) const {
    if (!std::isfinite(value)) {
        throw std::invalid_argument("Некорректный множитель цвета");
    }

    return Color(std::clamp(r_ * value, 0.0f, 1.0f), std::clamp(g_ * value, 0.0f, 1.0f),
                 std::clamp(b_ * value, 0.0f, 1.0f), std::clamp(a_ * value, 0.0f, 1.0f));
}
