#pragma once
#include <windows.h>
#include <vector>
class Object3Window
{
    public:
        Object3Window();
        bool Create(HINSTANCE hInstance,int nCmdShow);
    private:
        HWND hwnd;
        std::vector<double> data;
        static LRESULT CALLBACK WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam);
        LRESULT HandleMessage(UINT message,WPARAM wparam,LPARAM lparam);
        int ReadClipboard();
        void OnPaint();
        void DrawGraph(HDC hdc,RECT rc);
};
