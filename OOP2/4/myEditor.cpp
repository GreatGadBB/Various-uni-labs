#include <windows.h>
#include "myEditor.h"
#include "simpleObjects.h"
#include "rect.h"
#include "elps.h"
#include "lineCircle.h"
#include "cube.h"
static Shape* NewPoint(int Sx,int Sy,int Ex,int Ey)
{
    return new PointShape(Sx,Sy);
}
static Shape* NewLine(int Sx,int Sy,int Ex,int Ey)
{
    return new LineShape(Sx,Sy,Ex,Ey);
}
static Shape* NewRect(int Sx,int Sy,int Ex,int Ey)
{
    return new RectShape(Sx,Sy,Ex,Ey);
}
static Shape* NewEllipse(int Sx,int Sy,int Ex,int Ey)
{
    return new EllipseShape(Sx,Sy,Ex,Ey);
}
static Shape* NewLineCircle(int Sx,int Sy,int Ex,int Ey)
{
    return new LineCircleShape(Sx,Sy,Ex,Ey);
}
static Shape* NewCube(int Sx,int Sy,int Ex,int Ey)
{
    return new CubeShape(Sx,Sy,Ex,Ey);
}
struct ShapeType
{
    const wchar_t* name;
    Shape* (*create)(int Sx,int Sy,int Ex,int Ey);
    int ix1;
    int iy1;
    int ix2;
    int iy2;
};
static ShapeType types[]=
{
    {L"Point",NewPoint,12,12,12,12},
    {L"Line",NewLine,4,20,20,4},
    {L"Rectangle",NewRect,4,6,20,18},
    {L"Ellipse",NewEllipse,12,12,21,18},
    {L"Line with circles",NewLineCircle,7,17,17,7},
    {L"Cube",NewCube,2,2,22,22}
};
MyEditor::MyEditor()
{
    ObjectNumber=0;
    current=0;
    Drawing=false;
    Sx=0;
    Sy=0;
    Ex=0;
    Ey=0;
}
MyEditor::~MyEditor()
{
    for(int i=0;i<ObjectNumber;i++)
    {
        delete pcshape[i];
    }
}
int MyEditor::TypeCount()
{
    return sizeof(types)/sizeof(types[0]);
}
const wchar_t* MyEditor::TypeName(int index)
{
    return types[index].name;
}
void MyEditor::ShowTypeIcon(int index,HDC hdc)
{
    Shape* icon=types[index].create(types[index].ix1,types[index].iy1,types[index].ix2,types[index].iy2);
    icon->Show(hdc,false);
    delete icon;
}
int MyEditor::GetCurrent()
{
    return current;
}
void MyEditor::SetCurrent(int index)
{
    current=index;
}
bool MyEditor::IsDrawing()
{
    return Drawing;
}
void MyEditor::OnLButtonDown(int x,int y)
{
    Sx=x;
    Sy=y;
    Ex=x;
    Ey=y;
    Drawing=true;
}
void MyEditor::OnMouseMove(int x,int y)
{
    if(Drawing)
    {
        Ex=x;
        Ey=y;
    }
}
bool MyEditor::OnLButtonUp(int x,int y)
{
    if(!Drawing)
    {
        return false;
    }
    Drawing=false;
    Ex=x;
    Ey=y;
    if(ObjectNumber>=MAX_OBJECTS)
    {
        return false;
    }
    pcshape[ObjectNumber]=types[current].create(Sx,Sy,Ex,Ey);
    ObjectNumber++;
    return true;
}
void MyEditor::OnPaint(HDC hdc)
{
    for(int i=0;i<ObjectNumber;i++)
    {
        pcshape[i]->Show(hdc,false);
    }
    if(Drawing)
    {
        Shape* trace=types[current].create(Sx,Sy,Ex,Ey);
        trace->Show(hdc,true);
        delete trace;
    }
}
