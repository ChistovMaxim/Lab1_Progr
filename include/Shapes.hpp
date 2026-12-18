#pragma once
#include <vector>

#include "IShape.hpp"
#include "Color.hpp"

class Rectangle : public IShape {
private:
    int cx_;
    int cy_;

    int width_;
    int height_;

    Color outlineColor_;
    Color fillColor_;

    int thickness_;
    bool filled_;

public:
    Rectangle(int cx, int cy, int width, int height, const Color& outlineColor,
              const Color& fillColor, int thickness = 1, bool filled = false);

    void draw(Canvas& canvas) const override;
};

class NestedSquares : public IShape {
private:
    int cx_;
    int cy_;

    int side_;
    int count_;
    int step_;

    Color startColor_;
    Color endColor_;

public:
    NestedSquares(int cx, int cy, int side, int count, int step, const Color& startColor,
                  const Color& endColor);

    void draw(Canvas& canvas) const override;
};

enum class LineAlgorithm { Wu, Bresenham };

class LineSegment : public IShape {
private:
    int x0_;
    int y0_;
    int x1_;
    int y1_;

    Color color_;
    int thickness_;
    LineAlgorithm algorithm_;

    void drawWu(Canvas& canvas) const;
    void drawBresenham(Canvas& canvas) const;

public:
    LineSegment(int x0, int y0, int x1, int y1, const Color& color, LineAlgorithm algorithm,
                int thickness = 1);

    void draw(Canvas& canvas) const override;
};

struct Point {
    int x;
    int y;
};

class Polygon : public IShape {
private:
    std::vector<Point> vertices_;
    Color color_;
    int thickness_;

public:
    Polygon(const std::vector<Point>& vertices, const Color& color, int thickness = 1);

    void draw(Canvas& canvas) const override;
};
