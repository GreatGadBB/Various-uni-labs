#include <windows.h>
#include "elps.h"
Ellips::Ellips(int Sx,int Sy,int Ex,int Ey):Shapes(2*Sx-Ex,2*Sy-Ey,Ex,Ey){}
void Ellips::AddObject(HDC hdc,bool rubber)
{
    HPEN oldPen=(HPEN)SelectObject(hdc,GetStockObject(BLACK_PEN));
    HBRUSH oldBrush=(HBRUSH)SelectObject(hdc,GetStockObject(NULL_BRUSH));
    Ellipse(hdc,Sx,Sy,Ex,Ey);
    SelectObject(hdc,oldPen);
    SelectObject(hdc,oldBrush);
}