#pragma once
#include "shapes.h"
class Rectangl : public Shapes
{
    public:
        Rectangl(int Sx, int Sy, int Ex, int Ey);
        void AddObject(HDC hdc,bool rubber) override;
};