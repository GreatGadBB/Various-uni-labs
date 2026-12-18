#pragma once
#include <windows.h>
#include "shape.h"
const int MAX_OBJECTS=120;
class MyEditor
{
    public:
        MyEditor();
        ~MyEditor();
        int TypeCount();
        const wchar_t* TypeName(int index);
        void ShowTypeIcon(int index,HDC hdc);
        int GetCurrent();
        void SetCurrent(int index);
        bool IsDrawing();
        void OnLButtonDown(int x,int y);
        void OnMouseMove(int x,int y);
        bool OnLButtonUp(int x,int y);
        void OnPaint(HDC hdc);
    private:
        Shape* pcshape[MAX_OBJECTS];
        int ObjectNumber;
        int current;
        bool Drawing;
        int Sx;
        int Sy;
        int Ex;
        int Ey;
};
