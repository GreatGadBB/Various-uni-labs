#pragma once
#include "shapes.h"
class Ellips : public Shapes
{
    public:
        Ellips(int Sx,int Sy,int Ex,int Ey);
        void AddObject(HDC hdc,bool rubber) override;
};