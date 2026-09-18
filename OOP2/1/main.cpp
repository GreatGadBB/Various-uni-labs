#include <iostream>
#include <windows.h>
#include "window1.h"
#include "window2.h"
HWND resultSelection;
HWND resultText;
const int IDwork1=1;
const int IDwork2=2;
LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wparam,
    LPARAM lparam
)
{
    switch(message)
    {
        case WM_COMMAND:
        {
            int id=LOWORD(wparam);
            if(id==IDwork1)
            {
                work1(hwnd, resultSelection);
            }
            if(id==IDwork2)
            {
                work2(hwnd, resultText);
            }
            return 0;
        }
        case WM_DESTROY:
        {
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
)
{
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=L"MainLabWindow";
    RegisterClassW(&wc);
    HWND mainHwnd = CreateWindowExW(0,L"MainLabWindow",L"lab 1",WS_VISIBLE|WS_OVERLAPPEDWINDOW,135,50,400,300,NULL,NULL,hInstance,NULL);
    HMENU menu=CreateMenu();
    AppendMenuW(menu,MF_STRING,IDwork1,L"Work 1");
    AppendMenuW(menu,MF_STRING,IDwork2,L"Work 2");
    SetMenu(mainHwnd,menu);
    // HWND btn1 = CreateWindowExW(0,L"BUTTON",L"Work 1",WS_VISIBLE|WS_CHILD,50,50,150,40,mainHwnd,(HMENU)IDwork1,hInstance,NULL);
    // HWND btn2 = CreateWindowExW(0,L"BUTTON",L"Work 2",WS_VISIBLE|WS_CHILD,220,50,150,40,mainHwnd,(HMENU)IDwork2,hInstance,NULL);
    resultSelection = CreateWindowExW(0,L"STATIC",L"",WS_VISIBLE|WS_CHILD,50,120,300,30,mainHwnd,NULL,hInstance,NULL);
    resultText = CreateWindowExW(0,L"STATIC",L"",WS_VISIBLE|WS_CHILD,50,160,300,30,mainHwnd,NULL,hInstance,NULL);
    MSG msg={};
    while(GetMessageW(&msg,NULL,0,0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}
