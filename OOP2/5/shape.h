#pragma once
#include <windows.h>
class Shape
{
    public:
        Shape(int Sx,int Sy,int Ex,int Ey)
        {
            this->Sx=Sx;
            this->Sy=Sy;
            this->Ex=Ex;
            this->Ey=Ey;
            color=RGB(0,0,0);
            filled=true;
            highlight=false;
        }
        virtual ~Shape(){}
        virtual void Show(HDC hdc,bool rubber)=0;
        void SetHighlight(bool highlight)
        {
            this->highlight=highlight;
        }
    protected:
        int Sx;
        int Sy;
        int Ex;
        int Ey;
        COLORREF color;
        bool filled;
        bool highlight;
        void Set(int Sx,int Sy,int Ex,int Ey)
        {
            this->Sx=Sx;
            this->Sy=Sy;
            this->Ex=Ex;
            this->Ey=Ey;
        }
        HPEN MakePen(bool rubber)
        {
            if(rubber)
            {
                return CreatePen(PS_DASH,1,RGB(0,0,0));
            }
            if(highlight)
            {
                return CreatePen(PS_SOLID,3,RGB(255,140,0));
            }
            return CreatePen(PS_SOLID,1,color);
        }
};
