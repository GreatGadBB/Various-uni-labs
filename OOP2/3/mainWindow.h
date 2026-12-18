#pragma once
#include <windows.h>
#include "shapes.h"
const int MAX_OBJECTS=120;
const int ID_EXIT=1;
const int ID_POINT=2;
const int ID_LINE=3;
const int ID_RECT=4;
const int ID_ELLIPSE=5;
const int ID_ABOUT=6;
class MainWindow
{
    public:
        MainWindow();
        ~MainWindow();
        bool Create(HINSTANCE hInstance,int nCmdShow);
    private:
        HWND hwnd;
        HWND toolbar;
        Shapes* pcshape[MAX_OBJECTS];
        int ObjectNumber;
        int CurrentObjectID;
        bool Drawing;
        int Sx;
        int Sy;
        int Ex;
        int Ey;
        static LRESULT CALLBACK WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam);
        LRESULT HandleMessage(UINT message,WPARAM wparam,LPARAM lparam);
        void OnCreate();
        void OnSize();
        void OnCommand(int id);
        void OnInitMenuPopup(HMENU menu);
        LRESULT OnNotify(LPARAM lparam);
        void OnLButtonDown(int x,int y);
        void OnMouseMove(int x,int y);
        void OnLButtonUp(int x,int y);
        void OnPaint();
        void CreateMenus();
        void CreateToolbar();
        HIMAGELIST CreateIcons();
        void SetCurrentObject(int id);
        Shapes* CreateShape(int id,int Sx,int Sy,int Ex,int Ey);
};
