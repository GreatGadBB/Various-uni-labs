#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include "mainWindow.h"
#include "simpleObjects.h"
#include "rect.h"
#include "elps.h"
#pragma comment(lib,"comctl32.lib")
#pragma comment(lib,"gdi32.lib")
#pragma comment(lib,"user32.lib")
MainWindow::MainWindow()
{
    hwnd=NULL;
    toolbar=NULL;
    ObjectNumber=0;
    CurrentObjectID=ID_POINT;
    Drawing=false;
    Sx=0;
    Sy=0;
    Ex=0;
    Ey=0;
}
MainWindow::~MainWindow()
{
    for(int i=0;i<ObjectNumber;i++)
    {
        delete pcshape[i];
    }
}
bool MainWindow::Create(HINSTANCE hInstance,int nCmdShow)
{
    INITCOMMONCONTROLSEX icc={sizeof(icc),ICC_BAR_CLASSES};
    InitCommonControlsEx(&icc);
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=L"PaintWindow3";
    wc.hCursor=LoadCursorW(NULL,(LPCWSTR)IDC_ARROW);
    RegisterClassW(&wc);
    hwnd=CreateWindowExW(0,L"PaintWindow3",L"Lab3",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,300,150,600,400,NULL,NULL,hInstance,this);
    if(hwnd==NULL)
    {
        return false;
    }
    ShowWindow(hwnd,nCmdShow);
    return true;
}
LRESULT CALLBACK MainWindow::WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam)
{
    MainWindow* self;
    if(message==WM_NCCREATE)
    {
        self=(MainWindow*)((CREATESTRUCTW*)lparam)->lpCreateParams;
        self->hwnd=hwnd;
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,(LONG_PTR)self);
    }
    else
    {
        self=(MainWindow*)GetWindowLongPtrW(hwnd,GWLP_USERDATA);
    }
    if(self!=NULL)
    {
        return self->HandleMessage(message,wparam,lparam);
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
LRESULT MainWindow::HandleMessage(UINT message,WPARAM wparam,LPARAM lparam)
{
    switch(message)
    {
        case WM_CREATE:
        {
            OnCreate();
            return 0;
        }
        case WM_SIZE:
        {
            OnSize();
            return 0;
        }
        case WM_COMMAND:
        {
            OnCommand(LOWORD(wparam));
            return 0;
        }
        case WM_INITMENUPOPUP:
        {
            OnInitMenuPopup((HMENU)wparam);
            return 0;
        }
        case WM_NOTIFY:
        {
            return OnNotify(lparam);
        }
        case WM_LBUTTONDOWN:
        {
            OnLButtonDown(GET_X_LPARAM(lparam),GET_Y_LPARAM(lparam));
            return 0;
        }
        case WM_MOUSEMOVE:
        {
            OnMouseMove(GET_X_LPARAM(lparam),GET_Y_LPARAM(lparam));
            return 0;
        }
        case WM_LBUTTONUP:
        {
            OnLButtonUp(GET_X_LPARAM(lparam),GET_Y_LPARAM(lparam));
            return 0;
        }
        case WM_ERASEBKGND:
        {
            return 1;
        }
        case WM_PAINT:
        {
            OnPaint();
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
void MainWindow::OnCreate()
{
    CreateMenus();
    CreateToolbar();
    SetCurrentObject(CurrentObjectID);
}
void MainWindow::OnSize()
{
    if(toolbar!=NULL)
    {
        SendMessageW(toolbar,TB_AUTOSIZE,0,0);
    }
}
void MainWindow::CreateMenus()
{
    HMENU MainMenu=CreateMenu();
    HMENU FileMenu=CreateMenu();
    HMENU ObjectMenu=CreateMenu();
    HMENU HelpMenu=CreateMenu();
    AppendMenuW(FileMenu,MF_STRING,ID_EXIT,L"Exit");
    AppendMenuW(ObjectMenu,MF_STRING,ID_POINT,L"Point");
    AppendMenuW(ObjectMenu,MF_STRING,ID_LINE,L"Line");
    AppendMenuW(ObjectMenu,MF_STRING,ID_RECT,L"Rectangle");
    AppendMenuW(ObjectMenu,MF_STRING,ID_ELLIPSE,L"Ellipse");
    AppendMenuW(HelpMenu,MF_STRING,ID_ABOUT,L"About");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)FileMenu,L"File");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)ObjectMenu,L"Objects");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)HelpMenu,L"Help");
    SetMenu(hwnd,MainMenu);
}
HIMAGELIST MainWindow::CreateIcons()
{
    const COLORREF transparent=RGB(255,0,255);
    HIMAGELIST list=ImageList_Create(24,24,ILC_COLOR24|ILC_MASK,4,0);
    HDC screen=GetDC(NULL);
    HDC mem=CreateCompatibleDC(screen);
    HBRUSH background=CreateSolidBrush(transparent);
    HPEN pen=CreatePen(PS_SOLID,2,RGB(0,0,0));
    RECT rc={0,0,24,24};
    for(int i=0;i<4;i++)
    {
        HBITMAP bmp=CreateCompatibleBitmap(screen,24,24);
        HBITMAP oldBmp=(HBITMAP)SelectObject(mem,bmp);
        FillRect(mem,&rc,background);
        HPEN oldPen=(HPEN)SelectObject(mem,pen);
        HBRUSH oldBrush;
        if(i==0)
        {
            oldBrush=(HBRUSH)SelectObject(mem,GetStockObject(BLACK_BRUSH));
            Ellipse(mem,8,8,16,16);
        }
        else if(i==1)
        {
            oldBrush=(HBRUSH)SelectObject(mem,GetStockObject(NULL_BRUSH));
            MoveToEx(mem,4,20,NULL);
            LineTo(mem,20,4);
        }
        else if(i==2)
        {
            oldBrush=(HBRUSH)SelectObject(mem,GetStockObject(WHITE_BRUSH));
            Rectangle(mem,4,6,20,18);
        }
        else
        {
            oldBrush=(HBRUSH)SelectObject(mem,GetStockObject(NULL_BRUSH));
            Ellipse(mem,3,5,21,19);
        }
        SelectObject(mem,oldPen);
        SelectObject(mem,oldBrush);
        SelectObject(mem,oldBmp);
        ImageList_AddMasked(list,bmp,transparent);
        DeleteObject(bmp);
    }
    DeleteObject(pen);
    DeleteObject(background);
    DeleteDC(mem);
    ReleaseDC(NULL,screen);
    return list;
}
void MainWindow::CreateToolbar()
{
    HINSTANCE hInstance=GetModuleHandleW(NULL);
    toolbar=CreateWindowExW(0,TOOLBARCLASSNAMEW,NULL,WS_CHILD|WS_VISIBLE|CCS_TOP|TBSTYLE_FLAT|TBSTYLE_TOOLTIPS,0,0,0,0,hwnd,(HMENU)100,hInstance,NULL);
    SendMessageW(toolbar,TB_SETUNICODEFORMAT,TRUE,0);
    SendMessageW(toolbar,TB_BUTTONSTRUCTSIZE,sizeof(TBBUTTON),0);
    SendMessageW(toolbar,TB_SETIMAGELIST,0,(LPARAM)CreateIcons());
    TBBUTTON buttons[4]={};
    for(int i=0;i<4;i++)
    {
        buttons[i].iBitmap=i;
        buttons[i].idCommand=ID_POINT+i;
        buttons[i].fsState=TBSTATE_ENABLED;
        buttons[i].fsStyle=TBSTYLE_CHECKGROUP;
    }
    SendMessageW(toolbar,TB_ADDBUTTONS,4,(LPARAM)buttons);
    SendMessageW(toolbar,TB_AUTOSIZE,0,0);
}
void MainWindow::SetCurrentObject(int id)
{
    CurrentObjectID=id;
    for(int i=ID_POINT;i<=ID_ELLIPSE;i++)
    {
        SendMessageW(toolbar,TB_CHECKBUTTON,i,MAKELONG(i==id,0));
    }
}
void MainWindow::OnCommand(int id)
{
    if(id>=ID_POINT && id<=ID_ELLIPSE)
    {
        SetCurrentObject(id);
    }
    else if(id==ID_EXIT)
    {
        DestroyWindow(hwnd);
    }
    else if(id==ID_ABOUT)
    {
        MessageBoxW(hwnd,L"Lab3",L"help",MB_OK);
    }
}
void MainWindow::OnInitMenuPopup(HMENU menu)
{
    for(int i=ID_POINT;i<=ID_ELLIPSE;i++)
    {
        CheckMenuItem(menu,i,MF_BYCOMMAND|(i==CurrentObjectID?MF_CHECKED:MF_UNCHECKED));
    }
}
LRESULT MainWindow::OnNotify(LPARAM lparam)
{
    NMHDR* header=(NMHDR*)lparam;
    if(header->code==TTN_GETDISPINFOW)
    {
        NMTTDISPINFOW* info=(NMTTDISPINFOW*)lparam;
        switch(info->hdr.idFrom)
        {
            case ID_POINT:
            {
                info->lpszText=(LPWSTR)L"Point";
                break;
            }
            case ID_LINE:
            {
                info->lpszText=(LPWSTR)L"Line";
                break;
            }
            case ID_RECT:
            {
                info->lpszText=(LPWSTR)L"Rectangle";
                break;
            }
            case ID_ELLIPSE:
            {
                info->lpszText=(LPWSTR)L"Ellipse";
                break;
            }
        }
    }
    return 0;
}
Shapes* MainWindow::CreateShape(int id,int Sx,int Sy,int Ex,int Ey)
{
    if(id==ID_POINT)
    {
        return new Point(Sx,Sy);
    }
    if(id==ID_LINE)
    {
        return new Line(Sx,Sy,Ex,Ey);
    }
    if(id==ID_RECT)
    {
        return new Rectangl(Sx,Sy,Ex,Ey);
    }
    return new Ellips(Sx,Sy,Ex,Ey);
}
void MainWindow::OnLButtonDown(int x,int y)
{
    Sx=x;
    Sy=y;
    Ex=x;
    Ey=y;
    Drawing=true;
    SetCapture(hwnd);
}
void MainWindow::OnMouseMove(int x,int y)
{
    if(Drawing)
    {
        Ex=x;
        Ey=y;
        InvalidateRect(hwnd,NULL,FALSE);
    }
}
void MainWindow::OnLButtonUp(int x,int y)
{
    if(!Drawing)
    {
        return;
    }
    Drawing=false;
    ReleaseCapture();
    Ex=x;
    Ey=y;
    if(ObjectNumber<MAX_OBJECTS)
    {
        pcshape[ObjectNumber]=CreateShape(CurrentObjectID,Sx,Sy,Ex,Ey);
        ObjectNumber++;
    }
    else
    {
        MessageBeep(MB_OK);
    }
    InvalidateRect(hwnd,NULL,FALSE);
}
void MainWindow::OnPaint()
{
    PAINTSTRUCT ps;
    HDC hdc=BeginPaint(hwnd,&ps);
    RECT rc;
    GetClientRect(hwnd,&rc);
    if(rc.right>0 && rc.bottom>0)
    {
        HDC mem=CreateCompatibleDC(hdc);
        HBITMAP bmp=CreateCompatibleBitmap(hdc,rc.right,rc.bottom);
        HBITMAP oldBmp=(HBITMAP)SelectObject(mem,bmp);
        FillRect(mem,&rc,(HBRUSH)GetStockObject(WHITE_BRUSH));
        for(int i=0;i<ObjectNumber;i++)
        {
            pcshape[i]->AddObject(mem,false);
        }
        if(Drawing)
        {
            Shapes* trace=CreateShape(CurrentObjectID,Sx,Sy,Ex,Ey);
            trace->AddObject(mem,true);
            delete trace;
        }
        BitBlt(hdc,0,0,rc.right,rc.bottom,mem,0,0,SRCCOPY);
        SelectObject(mem,oldBmp);
        DeleteObject(bmp);
        DeleteDC(mem);
    }
    EndPaint(hwnd,&ps);
}
