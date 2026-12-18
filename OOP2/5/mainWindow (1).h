#pragma once
#include <windows.h>
#include <commctrl.h>
#include "myTable.h"
const int ID_EXIT=1;
const int ID_ABOUT=2;
const int ID_OPEN=3;
const int ID_SAVE=4;
const int ID_TABLE=5;
const int ID_TOOLBAR=50;
const int FIRST_SHAPE_ID=100;
class MainWindow
{
    public:
        MainWindow();
        bool Create(HINSTANCE hInstance,int nCmdShow);
    private:
        HWND hwnd;
        HWND toolbar;
        MyTable table;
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
        void OnDestroy();
        void OnToggleTable();
        void OnSaveFile();
        void OnOpenFile();
        void CreateMenus();
        void CreateToolbar();
        HIMAGELIST CreateIcons();
        void SetCurrentObject(int index);
        void UpdateTable();
};
