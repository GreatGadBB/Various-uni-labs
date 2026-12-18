#pragma once
#include "shape.h"
class EllipseShape : public virtual Shape
{
    public:
        EllipseShape(int Sx, int Sy, int Ex, int Ey);
        void Show(HDC hdc,bool rubber) override;
};
