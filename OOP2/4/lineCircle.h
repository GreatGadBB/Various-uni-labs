#pragma once
#include "simpleObjects.h"
#include "elps.h"
class LineCircleShape : public LineShape, public EllipseShape
{
    public:
        LineCircleShape(int Sx, int Sy, int Ex, int Ey);
        void Show(HDC hdc,bool rubber) override;
};
