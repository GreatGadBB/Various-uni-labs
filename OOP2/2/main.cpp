#include <iostream>
#include <windows.h>
#include "shapes.h"
#include "simpleObjects.h"
#include "rect.h"
#include "elps.h"
Shapes* pcshape[119];
int ObjectNumber=0;
int CurrentObjectID=0;
int Sx=0;
int Ex=0;
int Sy=0;
int Ey=0;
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
            if(id==2)
            {
                CurrentObjectID=1;
            }
            else if(id==3)
            {
                CurrentObjectID=2;
            }
            else if(id==4)
            {
                CurrentObjectID=3;
            }
            else if(id==5)
            {
                CurrentObjectID=4;
            }
            return 0;
        }
        case WM_LBUTTONDOWN:
        {
            Sx=LOWORD(lparam);
            Sy=HIWORD(lparam);
            return 0;
        }
        case WM_LBUTTONUP:
        {
            Ex=LOWORD(lparam);
            Ey=HIWORD(lparam);
            if(CurrentObjectID==1)
            {
                Point* point=new Point(Sx,Sy);
                pcshape[ObjectNumber]=point;
                ObjectNumber++;
            };
            if(CurrentObjectID==2)
            {
                Line* line=new Line(Sx,Sy,Ex,Ey);
                pcshape[ObjectNumber]=line;
                ObjectNumber++;
            };
            if(CurrentObjectID==3)
            {
                Rectangl* rect=new Rectangl(2*Sx-Ex,2*Sy-Ey,Ex,Ey);
                pcshape[ObjectNumber]=rect;
                ObjectNumber++;
            };
            if(CurrentObjectID==4)
            {
                Ellips* elps=new Ellips(Sx,Sy,Ex,Ey);
                pcshape[ObjectNumber]=elps;
                ObjectNumber++;
            };
            InvalidateRect(hwnd,NULL,TRUE);
            return 0;
        }
        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc=BeginPaint(hwnd,&ps);
            for(int i=0;i<ObjectNumber;i++)
            {
                pcshape[i]->AddObject(hdc);
            };
            EndPaint(hwnd,&ps);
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
    wc.lpszClassName=L"PaintWindow";
    RegisterClassW(&wc);
    HWND MainWindow=CreateWindowExW(0,L"PaintWindow",L"Lab2",WS_VISIBLE|WS_OVERLAPPEDWINDOW,300,150,600,400,NULL,NULL,hInstance,NULL);
    HMENU MainMenu=CreateMenu();
    HMENU ObjectMenu=CreateMenu();
    AppendMenuW(ObjectMenu,MF_STRING,2,L"Point");
    AppendMenuW(ObjectMenu,MF_STRING,3,L"Line");
    AppendMenuW(ObjectMenu,MF_STRING,4,L"Rectangle");
    AppendMenuW(ObjectMenu,MF_STRING,5,L"Ellipse");
    AppendMenuW(MainMenu,MF_STRING,1,L"File");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)ObjectMenu,L"Objects");
    AppendMenuW(MainMenu,MF_STRING,6,L"Help");
    SetMenu(MainWindow,MainMenu);

    MSG msg={};
    while(GetMessageW(&msg,NULL,0,0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}
