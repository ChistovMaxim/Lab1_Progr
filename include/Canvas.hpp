#pragma once

#include "Image.hpp"

class Canvas {
private:
    Image& image_;
    Color penColor_;
    bool antiAliasing_;

public:
    explicit Canvas(Image& image);

    void setPenColor(const Color& color) { penColor_ = color; }

    const Color& getPenColor() const { return penColor_; }

    void setAntiAliasing(bool enabled) { antiAliasing_ = enabled; }

    bool isAntiAliasing() const { return antiAliasing_; }

    int getWidth() const { return image_.getWidth(); }

    int getHeight() const { return image_.getHeight(); }

    bool isInside(int x, int y) const { return image_.isInside(x, y); }

    void drawPixel(int x, int y) { drawPixel(x, y, penColor_); }

    void drawPixel(int x, int y, const Color& color);

    void blendPixel(int x, int y, const Color& color, float coverage);

    const Color& getPixel(int x, int y) const;

    void clear(const Color& color = Color());
};
