#include <windows.h>
#include "elps.h"
Ellips::Ellips(int Sx, int Sy, int Ex, int Ey):Shapes(Sx,Sy,Ex,Ey){}
void Ellips::AddObject(HDC hdc)
{
    HPEN pen=CreatePen(PS_SOLID,1,RGB(0,0,0));
    HBRUSH brush=CreateSolidBrush(RGB(255,255,0));
    HPEN oldPen=(HPEN)SelectObject(hdc,pen);
    HBRUSH oldBrush=(HBRUSH)SelectObject(hdc,brush);
    Ellipse(hdc,Ex,Ey,Sx,Sy);
    SelectObject(hdc,oldPen);
    SelectObject(hdc,oldBrush);
    DeleteObject(pen);
    DeleteObject(brush);
};