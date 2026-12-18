#include <windows.h>
#include "lineCircle.h"
const int CIRCLE_R=5;
LineCircleShape::LineCircleShape(int Sx, int Sy, int Ex, int Ey):Shape(Sx,Sy,Ex,Ey),LineShape(Sx,Sy,Ex,Ey),EllipseShape(Sx,Sy,Ex,Ey)
{
    color=RGB(200,0,0);
}
void LineCircleShape::Show(HDC hdc,bool rubber)
{
    // запам'ятали координати лінії, бо нижче Set їх змінює
    int x1=Sx;
    int y1=Sy;
    int x2=Ex;
    int y2=Ey;
    LineShape::Show(hdc,rubber);
    Set(x1-CIRCLE_R,y1-CIRCLE_R,x1+CIRCLE_R,y1+CIRCLE_R);
    EllipseShape::Show(hdc,rubber);
    Set(x2-CIRCLE_R,y2-CIRCLE_R,x2+CIRCLE_R,y2+CIRCLE_R);
    EllipseShape::Show(hdc,rubber);
    Set(x1,y1,x2,y2);
}
