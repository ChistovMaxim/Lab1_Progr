#pragma once

#include "Shapes.hpp"

class Canvas;

class FloodFill {
public:
    static void fill(Canvas& canvas, Point seed, const Color& color, float tolerance = 0.0f);
};
