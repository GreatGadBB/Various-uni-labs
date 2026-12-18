#include <windows.h>
#include "elps.h"
EllipseShape::EllipseShape(int Sx, int Sy, int Ex, int Ey):Shape(2*Sx-Ex,2*Sy-Ey,Ex,Ey){}
void EllipseShape::Show(HDC hdc,bool rubber)
{
    HPEN pen=MakePen(rubber);
    HPEN oldPen=(HPEN)SelectObject(hdc,pen);
    HBRUSH oldBrush=(HBRUSH)SelectObject(hdc,GetStockObject(NULL_BRUSH));
    Ellipse(hdc,Sx,Sy,Ex,Ey);
    SelectObject(hdc,oldPen);
    SelectObject(hdc,oldBrush);
    DeleteObject(pen);
}
