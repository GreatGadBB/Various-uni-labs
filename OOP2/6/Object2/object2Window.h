#pragma once
#include <windows.h>
#include <vector>
class Object2Window
{
    public:
        Object2Window();
        bool Create(HINSTANCE hInstance,int nCmdShow);
    private:
        HWND hwnd;
        std::vector<double> data;
        int scrollY;
        static LRESULT CALLBACK WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam);
        LRESULT HandleMessage(UINT message,WPARAM wparam,LPARAM lparam);
        bool OnCopyData(COPYDATASTRUCT* cds);
        void Generate(int n,double Min,double Max);
        bool WriteClipboard();
        void OnPaint();
        void OnSize();
        void OnVScroll(int code);
        void OnMouseWheel(int delta);
        int Columns();
        int TotalHeight();
        void UpdateScroll();
        void SetScroll(int y);
};
