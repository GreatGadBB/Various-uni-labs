#pragma once
#include <windows.h>
#include "rect.h"
#include "simpleObjects.h"
class CubeShape : public RectShape, public LineShape
{
    public:
        CubeShape(int Sx, int Sy, int Ex, int Ey);
        void Show(HDC hdc,bool rubber) override;
};
