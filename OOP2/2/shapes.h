#pragma once
#include <windows.h>
class Shapes
{
    public:
        int Sx;
        int Sy;
        int Ex;
        int Ey;
        Shapes(int Sx,int Sy,int Ex,int Ey)
        {
            this->Sx=Sx;
            this->Ex=Ex;
            this->Sy=Sy;
            this->Ey=Ey;
        };
        virtual void AddObject(HDC hdc)=0;
};