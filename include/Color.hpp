#pragma once

#include <cstdint>

struct Color {
private:
    float r_{0.0f};
    float g_{0.0f};
    float b_{0.0f};
    float a_{1.0f};

public:
    Color() = default;

    Color(float red, float green, float blue, float alpha = 1.0f);

    static Color from_bytes(std::uint8_t red, std::uint8_t green, std::uint8_t blue,
                            std::uint8_t alpha = 255);

    float red() const { return r_; }

    float green() const { return g_; }

    float blue() const { return b_; }

    float alpha() const { return a_; }

    Color withAlpha(float alpha) const;

    float brightness() const;
    std::uint8_t to_grayscale() const;

    Color lerp(const Color& target, float t) const; // Линейная интерполяция
    Color blend(const Color& src) const;            // прозрачность

    Color operator+(const Color& other) const; // перегрузка операторов
    Color operator*(float value) const;
};
