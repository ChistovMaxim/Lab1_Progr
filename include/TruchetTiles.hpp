#pragma once

#include "IShape.hpp"
#include "Color.hpp"

enum class TruchetMode { Chessboard, Diagonal, Arcs };

class TruchetTiles : public IShape {
private:
    int columns_;
    int rows_;
    Color firstColor_;
    Color secondColor_;
    Color patternColor_;
    int margin_;
    TruchetMode mode_;

public:
    TruchetTiles(int columns, int rows, const Color& firstColor, const Color& secondColor,
                 const Color& patternColor, int margin, TruchetMode mode);

    void draw(Canvas& canvas) const override;
};
