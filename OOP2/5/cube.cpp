#include <windows.h>
#include <cstdlib>
#include "cube.h"
CubeShape::CubeShape(int Sx, int Sy, int Ex, int Ey):Shape(Sx,Sy,Ex,Ey),RectShape(Sx,Sy,Ex,Ey),LineShape(Sx,Sy,Ex,Ey)
{
    color=RGB(0,0,200);
    filled=false;
}
void CubeShape::Show(HDC hdc,bool rubber)
{
    // запам'ятали кути, які задав користувач
    int x1=Sx;
    int y1=Sy;
    int x2=Ex;
    int y2=Ey;
    int dirX=(x2>=x1)?1:-1;
    int dirY=(y2>=y1)?1:-1;
    int w=abs(x2-x1);
    int h=abs(y2-y1);
    int t=(w<h)?w:h;
    int a=2*t/3;        // сторона передньої грані
    int d=t-a;          // зсув задньої грані
    int fx=dirX*a;
    int fy=dirY*a;
    int ox=dirX*d;
    int oy=dirY*d;
    // передня та задня грані
    Set(x1,y1,x1+fx,y1+fy);
    RectShape::Show(hdc,rubber);
    Set(x1+ox,y1+oy,x1+ox+fx,y1+oy+fy);
    RectShape::Show(hdc,rubber);
    // чотири ребра між гранями
    Set(x1,y1,x1+ox,y1+oy);
    LineShape::Show(hdc,rubber);
    Set(x1+fx,y1,x1+fx+ox,y1+oy);
    LineShape::Show(hdc,rubber);
    Set(x1,y1+fy,x1+ox,y1+fy+oy);
    LineShape::Show(hdc,rubber);
    Set(x1+fx,y1+fy,x1+fx+ox,y1+fy+oy);
    LineShape::Show(hdc,rubber);
    Set(x1,y1,x2,y2);
}
