#pragma once
#include "shapes.h"
class Point : public Shapes
{
    public:
        Point(int x, int y);
        void AddObject(HDC hdc,bool rubber) override;
};
class Line : public Shapes
{
    public:
        Line(int Sx, int Sy, int Ex, int Ey);
        void AddObject(HDC hdc,bool rubber) override;
};