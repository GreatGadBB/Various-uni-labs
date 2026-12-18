#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>
#include "myEditor.h"
#include "simpleObjects.h"
#include "rect.h"
#include "elps.h"
#include "lineCircle.h"
#include "cube.h"
// кожна фігура вміє створити себе за чотирма координатами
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
    const wchar_t* name;                           // назва в меню, підказці та таблиці
    const char* code;                              // назва типу у файлі CSV
    Shape* (*create)(int Sx,int Sy,int Ex,int Ey); // створення фігури
    int ix1;                                       // координати для малювання іконки 24x24
    int iy1;
    int ix2;
    int iy2;
};
// ТАБЛИЦЯ ТИПІВ ФІГУР. Новий тип = новий клас + один рядок тут.
// Меню, кнопки Toolbar, підказки, таблиця та файл будуються з цієї таблиці автоматично.
static ShapeType types[]=
{
    {L"Крапка","Point",NewPoint,12,12,12,12},
    {L"Лінія","Line",NewLine,4,20,20,4},
    {L"Прямокутник","Rect",NewRect,4,6,20,18},
    {L"Еліпс","Ellipse",NewEllipse,12,12,21,18},
    {L"Лінія з кружечками","LineCircle",NewLineCircle,7,17,17,7},
    {L"Каркас куба","Cube",NewCube,2,2,22,22}
};
static int FindType(const char* code)
{
    for(int i=0;i<(int)(sizeof(types)/sizeof(types[0]));i++)
    {
        if(strcmp(types[i].code,code)==0)
        {
            return i;
        }
    }
    return -1;
}
MyEditor::MyEditor()
{
    ObjectNumber=0;
    selected=-1;
    current=0;
    Drawing=false;
    Sx=0;
    Sy=0;
    Ex=0;
    Ey=0;
}
MyEditor::~MyEditor()
{
    Clear();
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
    return Add(current,Sx,Sy,Ex,Ey);
}
bool MyEditor::Add(int type,int x1,int y1,int x2,int y2)
{
    if(ObjectNumber>=MAX_OBJECTS)
    {
        return false;
    }
    Item& item=items[ObjectNumber];
    item.shape=types[type].create(x1,y1,x2,y2);
    item.type=type;
    item.x1=x1;
    item.y1=y1;
    item.x2=x2;
    item.y2=y2;
    ObjectNumber++;
    return true;
}
void MyEditor::OnPaint(HDC hdc)
{
    for(int i=0;i<ObjectNumber;i++)
    {
        items[i].shape->Show(hdc,false);
    }
    if(Drawing)
    {
        Shape* trace=types[current].create(Sx,Sy,Ex,Ey);
        trace->Show(hdc,true);
        delete trace;
    }
}
int MyEditor::ObjectCount()
{
    return ObjectNumber;
}
const wchar_t* MyEditor::ObjectName(int index)
{
    return types[items[index].type].name;
}
void MyEditor::ObjectPoints(int index,int* x1,int* y1,int* x2,int* y2)
{
    *x1=items[index].x1;
    *y1=items[index].y1;
    *x2=items[index].x2;
    *y2=items[index].y2;
}
int MyEditor::GetSelected()
{
    return selected;
}
void MyEditor::Select(int index)
{
    if(index<0 || index>=ObjectNumber)
    {
        index=-1;
    }
    if(selected>=0)
    {
        items[selected].shape->SetHighlight(false);
    }
    selected=index;
    if(selected>=0)
    {
        items[selected].shape->SetHighlight(true);
    }
}
void MyEditor::Remove(int index)
{
    if(index<0 || index>=ObjectNumber)
    {
        return;
    }
    delete items[index].shape;
    for(int i=index;i<ObjectNumber-1;i++)
    {
        items[i]=items[i+1];
    }
    ObjectNumber--;
    if(selected==index)
    {
        selected=-1;
    }
    else if(selected>index)
    {
        selected--;
    }
}
void MyEditor::Clear()
{
    for(int i=0;i<ObjectNumber;i++)
    {
        delete items[i].shape;
    }
    ObjectNumber=0;
    selected=-1;
}
// формат CSV: type,x1,y1,x2,y2
bool MyEditor::Save(const wchar_t* path)
{
    HANDLE file=CreateFileW(path,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(file==INVALID_HANDLE_VALUE)
    {
        return false;
    }
    DWORD written;
    const char* header="type,x1,y1,x2,y2\r\n";
    WriteFile(file,header,(DWORD)strlen(header),&written,NULL);
    for(int i=0;i<ObjectNumber;i++)
    {
        char line[128];
        int length=sprintf(line,"%s,%d,%d,%d,%d\r\n",types[items[i].type].code,items[i].x1,items[i].y1,items[i].x2,items[i].y2);
        WriteFile(file,line,(DWORD)length,&written,NULL);
    }
    CloseHandle(file);
    return true;
}
bool MyEditor::Load(const wchar_t* path)
{
    HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(file==INVALID_HANDLE_VALUE)
    {
        return false;
    }
    std::string data;
    char buffer[4096];
    DWORD count;
    while(ReadFile(file,buffer,sizeof(buffer),&count,NULL) && count>0)
    {
        data.append(buffer,count);
    }
    CloseHandle(file);
    Clear();
    size_t start=0;
    while(start<data.size())
    {
        size_t end=data.find('\n',start);
        if(end==std::string::npos)
        {
            end=data.size();
        }
        std::string line=data.substr(start,end-start);
        start=end+1;
        char code[32];
        int x1;
        int y1;
        int x2;
        int y2;
        // рядок заголовка та пошкоджені рядки не розпізнаються і пропускаються
        if(sscanf(line.c_str(),"%31[^,],%d,%d,%d,%d",code,&x1,&y1,&x2,&y2)==5)
        {
            int type=FindType(code);
            if(type>=0)
            {
                Add(type,x1,y1,x2,y2);
            }
        }
    }
    return true;
}
