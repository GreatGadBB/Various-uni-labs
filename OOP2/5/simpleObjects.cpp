#include <windows.h>
#include "simpleObjects.h"
PointShape::PointShape(int x, int y):Shape(x,y,x,y){}
void PointShape::Show(HDC hdc,bool rubber)
{
    HPEN pen=MakePen(false);
    HPEN oldPen=(HPEN)SelectObject(hdc,pen);
    HBRUSH oldBrush=(HBRUSH)SelectObject(hdc,GetStockObject(BLACK_BRUSH));
    Ellipse(hdc,Sx-3,Sy-3,Sx+4,Sy+4);
    SelectObject(hdc,oldPen);
    SelectObject(hdc,oldBrush);
    DeleteObject(pen);
}
LineShape::LineShape(int Sx, int Sy, int Ex, int Ey):Shape(Sx,Sy,Ex,Ey){}
void LineShape::Show(HDC hdc,bool rubber)
{
    HPEN pen=MakePen(rubber);
    HPEN oldPen=(HPEN)SelectObject(hdc,pen);
    MoveToEx(hdc,Sx,Sy,NULL);
    LineTo(hdc,Ex,Ey);
    SelectObject(hdc,oldPen);
    DeleteObject(pen);
}
