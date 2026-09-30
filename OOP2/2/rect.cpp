#include <windows.h>
#include "rect.h"
Rectangl::Rectangl(int Sx, int Sy, int Ex, int Ey):Shapes(Sx,Sy,Ex,Ey){}
void Rectangl::AddObject(HDC hdc)
{
    HPEN pen=CreatePen(PS_SOLID,1,RGB(0,0,0));
    MoveToEx(hdc,Sx,Sy,NULL);
    LineTo(hdc,Sx,Ey);
    LineTo(hdc,Ex,Ey);
    LineTo(hdc,Ex,Sy);
    LineTo(hdc,Sx,Sy);
};