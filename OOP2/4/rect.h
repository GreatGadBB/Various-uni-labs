#pragma once
#include "shape.h"
class RectShape : public virtual Shape
{
    public:
        RectShape(int Sx, int Sy, int Ex, int Ey);
        void Show(HDC hdc,bool rubber) override;
};
