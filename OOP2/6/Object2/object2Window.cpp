#include <windows.h>
#include <windowsx.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include "object2Window.h"
#include "protocol.h"
const int ROW_H=22;
const int COL_W=100;
const int MARGIN=10;
Object2Window::Object2Window()
{
    hwnd=NULL;
    scrollY=0;
    srand(GetTickCount());
}
bool Object2Window::Create(HINSTANCE hInstance,int nCmdShow)
{
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=OBJECT2_CLASS;
    wc.hCursor=LoadCursorW(NULL,(LPCWSTR)IDC_ARROW);
    RegisterClassW(&wc);
    hwnd=CreateWindowExW(0,OBJECT2_CLASS,L"Object2 - vector",WS_OVERLAPPEDWINDOW|WS_VSCROLL,100,300,500,400,NULL,NULL,hInstance,this);
    if(hwnd==NULL)
    {
        return false;
    }
    ShowWindow(hwnd,nCmdShow);
    return true;
}
LRESULT CALLBACK Object2Window::WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam)
{
    Object2Window* self;
    if(message==WM_NCCREATE)
    {
        self=(Object2Window*)((CREATESTRUCTW*)lparam)->lpCreateParams;
        self->hwnd=hwnd;
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,(LONG_PTR)self);
    }
    else
    {
        self=(Object2Window*)GetWindowLongPtrW(hwnd,GWLP_USERDATA);
    }
    if(self!=NULL)
    {
        return self->HandleMessage(message,wparam,lparam);
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
LRESULT Object2Window::HandleMessage(UINT message,WPARAM wparam,LPARAM lparam)
{
    switch(message)
    {
        case WM_COPYDATA:
        {
            return OnCopyData((COPYDATASTRUCT*)lparam)?TRUE:FALSE;
        }
        case WM_SIZE:
        {
            OnSize();
            return 0;
        }
        case WM_VSCROLL:
        {
            OnVScroll(LOWORD(wparam));
            return 0;
        }
        case WM_MOUSEWHEEL:
        {
            OnMouseWheel(GET_WHEEL_DELTA_WPARAM(wparam));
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
bool Object2Window::OnCopyData(COPYDATASTRUCT* cds)
{
    if(cds->dwData!=CMD_GENERATE || cds->cbData!=sizeof(GenerateParams))
    {
        return false;
    }
    GenerateParams params=*(GenerateParams*)cds->lpData;
    if(params.n<1)
    {
        return false;
    }
    Generate(params.n,params.Min,params.Max);
    return WriteClipboard();
}
void Object2Window::Generate(int n,double Min,double Max)
{
    data.resize(n);
    for(int i=0;i<n;i++)
    {
        data[i]=Min+(Max-Min)*rand()/(double)RAND_MAX;
    }
    scrollY=0;
    wchar_t title[64];
    _snwprintf(title,64,L"Object2 - vector (n = %d)",n);
    title[63]=0;
    SetWindowTextW(hwnd,title);
    UpdateScroll();
    InvalidateRect(hwnd,NULL,FALSE);
}
bool Object2Window::WriteClipboard()
{
    std::string text;
    char buffer[64];
    for(size_t i=0;i<data.size();i++)
    {
        sprintf(buffer,"%.6f\r\n",data[i]);
        text+=buffer;
    }
    bool opened=false;
    for(int attempt=0;attempt<10 && !opened;attempt++)
    {
        opened=OpenClipboard(hwnd)!=0;
        if(!opened)
        {
            Sleep(20);
        }
    }
    if(!opened)
    {
        return false;
    }
    EmptyClipboard();
    HGLOBAL mem=GlobalAlloc(GMEM_MOVEABLE,text.size()+1);
    if(mem==NULL)
    {
        CloseClipboard();
        return false;
    }
    char* destination=(char*)GlobalLock(mem);
    memcpy(destination,text.c_str(),text.size()+1);
    GlobalUnlock(mem);
    SetClipboardData(CF_TEXT,mem);
    CloseClipboard();
    return true;
}
int Object2Window::Columns()
{
    RECT rc;
    GetClientRect(hwnd,&rc);
    int cols=(rc.right-2*MARGIN)/COL_W;
    if(cols<1)
    {
        cols=1;
    }
    return cols;
}
int Object2Window::TotalHeight()
{
    int cols=Columns();
    int rows=((int)data.size()+cols-1)/cols;
    return rows*ROW_H+2*MARGIN;
}
void Object2Window::UpdateScroll()
{
    RECT rc;
    GetClientRect(hwnd,&rc);
    int total=TotalHeight();
    int maxScroll=total-rc.bottom;
    if(maxScroll<0)
    {
        maxScroll=0;
    }
    if(scrollY>maxScroll)
    {
        scrollY=maxScroll;
    }
    SCROLLINFO si={};
    si.cbSize=sizeof(si);
    si.fMask=SIF_RANGE|SIF_PAGE|SIF_POS;
    si.nMin=0;
    si.nMax=total-1;
    si.nPage=rc.bottom;
    si.nPos=scrollY;
    SetScrollInfo(hwnd,SB_VERT,&si,TRUE);
}
void Object2Window::SetScroll(int y)
{
    RECT rc;
    GetClientRect(hwnd,&rc);
    int maxScroll=TotalHeight()-rc.bottom;
    if(maxScroll<0)
    {
        maxScroll=0;
    }
    if(y<0)
    {
        y=0;
    }
    if(y>maxScroll)
    {
        y=maxScroll;
    }
    if(y!=scrollY)
    {
        scrollY=y;
        UpdateScroll();
        InvalidateRect(hwnd,NULL,FALSE);
    }
}
void Object2Window::OnSize()
{
    UpdateScroll();
    InvalidateRect(hwnd,NULL,FALSE);
}
void Object2Window::OnVScroll(int code)
{
    SCROLLINFO si={};
    si.cbSize=sizeof(si);
    si.fMask=SIF_ALL;
    GetScrollInfo(hwnd,SB_VERT,&si);
    int y=scrollY;
    switch(code)
    {
        case SB_LINEUP:
        {
            y-=ROW_H;
            break;
        }
        case SB_LINEDOWN:
        {
            y+=ROW_H;
            break;
        }
        case SB_PAGEUP:
        {
            y-=(int)si.nPage;
            break;
        }
        case SB_PAGEDOWN:
        {
            y+=(int)si.nPage;
            break;
        }
        case SB_THUMBTRACK:
        case SB_THUMBPOSITION:
        {
            y=si.nTrackPos;
            break;
        }
        case SB_TOP:
        {
            y=0;
            break;
        }
        case SB_BOTTOM:
        {
            y=1<<30;
            break;
        }
    }
    SetScroll(y);
}
void Object2Window::OnMouseWheel(int delta)
{
    SetScroll(scrollY-(delta/WHEEL_DELTA)*3*ROW_H);
}
void Object2Window::OnPaint()
{
    PAINTSTRUCT ps;
    HDC hdc=BeginPaint(hwnd,&ps);
    FillRect(hdc,&ps.rcPaint,(HBRUSH)GetStockObject(WHITE_BRUSH));
    SetBkMode(hdc,TRANSPARENT);
    if(data.empty())
    {
        HGDIOBJ oldFont=SelectObject(hdc,GetStockObject(DEFAULT_GUI_FONT));
        const wchar_t* hint=L"Waiting ofr Lab6...";
        TextOutW(hdc,MARGIN,MARGIN,hint,(int)wcslen(hint));
        SelectObject(hdc,oldFont);
    }
    else
    {
        HGDIOBJ oldFont=SelectObject(hdc,GetStockObject(ANSI_FIXED_FONT));
        int cols=Columns();
        for(int i=0;i<(int)data.size();i++)
        {
            int x=MARGIN+(i%cols)*COL_W;
            int y=MARGIN+(i/cols)*ROW_H-scrollY;
            if(y+ROW_H<ps.rcPaint.top || y>ps.rcPaint.bottom)
            {
                continue;
            }
            char text[32];
            int length=sprintf(text,"%.3f",data[i]);
            TextOutA(hdc,x,y,text,length);
        }
        SelectObject(hdc,oldFont);
    }
    EndPaint(hwnd,&ps);
}
