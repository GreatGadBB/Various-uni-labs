#include <windows.h>
#include "rect.h"
Rectangl::Rectangl(int Sx, int Sy, int Ex, int Ey):Shapes(Sx,Sy,Ex,Ey){}
void Rectangl::AddObject(HDC hdc,bool rubber)
{
    HPEN oldPen=(HPEN)SelectObject(hdc,GetStockObject(BLACK_PEN));
    HBRUSH oldBrush=(HBRUSH)SelectObject(hdc,GetStockObject(rubber?NULL_BRUSH:WHITE_BRUSH));
    Rectangle(hdc,Sx,Sy,Ex,Ey);
    SelectObject(hdc,oldPen);
    SelectObject(hdc,oldBrush);
}