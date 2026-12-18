#include <windows.h>
#include "simpleObjects.h"
Point::Point(int x, int y):Shapes(x,y,x,y){}
void Point::AddObject(HDC hdc,bool rubber)
{
    HPEN oldPen=(HPEN)SelectObject(hdc,GetStockObject(BLACK_PEN));
    HBRUSH oldBrush=(HBRUSH)SelectObject(hdc,GetStockObject(BLACK_BRUSH));
    Ellipse(hdc,Sx-2,Sy-2,Sx+3,Sy+3);
    SelectObject(hdc,oldPen);
    SelectObject(hdc,oldBrush);
}
Line::Line(int Sx, int Sy, int Ex, int Ey):Shapes(Sx,Sy,Ex,Ey){}
void Line::AddObject(HDC hdc,bool rubber)
{
    HPEN oldPen=(HPEN)SelectObject(hdc,GetStockObject(BLACK_PEN));
    MoveToEx(hdc,Sx,Sy,NULL);
    LineTo(hdc,Ex,Ey);
    SelectObject(hdc,oldPen);
}