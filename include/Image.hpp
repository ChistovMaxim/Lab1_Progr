#pragma once

#include "Color.hpp"

#include <vector>

class Image {
private:
    int width_;
    int height_;
    std::vector<Color> pixels_;

public:
    Image(int width, int height, const Color& background = Color());

    int getWidth() const;
    int getHeight() const;
    bool isInside(int x, int y) const;

    Color& getPixel(int x, int y);
    const Color& getPixel(int x, int y) const;

    void clear(const Color& color = Color());
    void resize(int width, int height, const Color& background = Color());

    Color* data();
    const Color* data() const;
};
