#pragma once
#include <windows.h>
#include "rect.h"
#include "simpleObjects.h"
// каркас куба: множинне успадкування від RectShape (грані) та LineShape (ребра)
class CubeShape : public RectShape, public LineShape
{
    public:
        CubeShape(int Sx, int Sy, int Ex, int Ey);
        void Show(HDC hdc,bool rubber) override;
};
