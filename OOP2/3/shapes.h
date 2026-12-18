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
            this->Sy=Sy;
            this->Ex=Ex;
            this->Ey=Ey;
        }
        virtual ~Shapes(){}
        virtual void AddObject(HDC hdc,bool rubber)=0;
};