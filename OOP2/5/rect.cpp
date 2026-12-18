#include <windows.h>
#include "rect.h"
// ввід по двох протилежних кутах: координати йдуть у Shape без змін
RectShape::RectShape(int Sx, int Sy, int Ex, int Ey):Shape(Sx,Sy,Ex,Ey){}
void RectShape::Show(HDC hdc,bool rubber)
{
    HPEN pen=MakePen(rubber);
    HPEN oldPen=(HPEN)SelectObject(hdc,pen);
    // чорний контур з білим заповненням; гумовий слід і каркас - тільки контур
    HBRUSH oldBrush=(HBRUSH)SelectObject(hdc,GetStockObject((rubber||!filled)?NULL_BRUSH:WHITE_BRUSH));
    Rectangle(hdc,Sx,Sy,Ex,Ey);
    SelectObject(hdc,oldPen);
    SelectObject(hdc,oldBrush);
    DeleteObject(pen);
}
