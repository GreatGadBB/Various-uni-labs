#pragma once
#include "shape.h"
class PointShape : public Shape
{
    public:
        PointShape(int x, int y);
        void Show(HDC hdc,bool rubber) override;
};
class LineShape : public virtual Shape
{
    public:
        LineShape(int Sx, int Sy, int Ex, int Ey);
        void Show(HDC hdc,bool rubber) override;
};
