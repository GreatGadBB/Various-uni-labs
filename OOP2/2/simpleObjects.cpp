#include <windows.h>
#include "simpleObjects.h"
Point::Point(int x, int y):Shapes(x,y,x,y){}
void Point::AddObject(HDC hdc)
{
    SetPixel(hdc,Sx,Sy,RGB(0,0,0));
}
Line::Line(int Sx, int Sy, int Ex, int Ey):Shapes(Sx,Sy,Ex,Ey){}
void Line::AddObject(HDC hdc)
{
    HPEN pen=CreatePen(PS_DASH,1,RGB(0,0,0));
    HPEN oldPen=(HPEN)SelectObject(hdc,pen);
    MoveToEx(hdc,Sx,Sy,NULL);
    LineTo(hdc,Ex,Ey);
    SelectObject(hdc,oldPen);
    DeleteObject(pen);
}