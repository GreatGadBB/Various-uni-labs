#pragma once
#include <windows.h>
#include "paramDialog.h"
const int ID_RUN=1;
const int ID_EXIT=2;
const UINT WM_RUN_WORK=WM_APP+10;
class MainWindow
{
    public:
        MainWindow();
        bool Create(HINSTANCE hInstance,int nCmdShow);
        bool PreTranslate(MSG* msg);
    private:
        HWND hwnd;
        HWND status;
        ParamDialog dialog;
        int n;
        double Min;
        double Max;
        static LRESULT CALLBACK WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam);
        LRESULT HandleMessage(UINT message,WPARAM wparam,LPARAM lparam);
        void OnCreate();
        void OnSize();
        void OnCommand(int id);
        void OnRunWork();
        void OnDestroy();
        HWND FindOrStart(const wchar_t* className,const wchar_t* exeName);
        void ArrangeWindows(HWND object2,HWND object3);
        void SetStatus(const wchar_t* text);
        void CloseProgram(const wchar_t* className);
};
