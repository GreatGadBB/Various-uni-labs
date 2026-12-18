#pragma once
#include "simpleObjects.h"
#include "elps.h"
// лінія з кружечками на кінцях: множинне успадкування від LineShape та EllipseShape
class LineCircleShape : public LineShape, public EllipseShape
{
    public:
        LineCircleShape(int Sx, int Sy, int Ex, int Ey);
        void Show(HDC hdc,bool rubber) override;
};
