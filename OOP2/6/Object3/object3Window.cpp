#include <windows.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "object3Window.h"
#include "protocol.h"
Object3Window::Object3Window()
{
    hwnd=NULL;
}
bool Object3Window::Create(HINSTANCE hInstance,int nCmdShow)
{
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=OBJECT3_CLASS;
    wc.hCursor=LoadCursorW(NULL,(LPCWSTR)IDC_ARROW);
    RegisterClassW(&wc);
    hwnd=CreateWindowExW(0,OBJECT3_CLASS,L"Object3 - graphic",WS_OVERLAPPEDWINDOW,650,300,500,400,NULL,NULL,hInstance,this);
    if(hwnd==NULL)
    {
        return false;
    }
    ShowWindow(hwnd,nCmdShow);
    return true;
}
LRESULT CALLBACK Object3Window::WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam)
{
    Object3Window* self;
    if(message==WM_NCCREATE)
    {
        self=(Object3Window*)((CREATESTRUCTW*)lparam)->lpCreateParams;
        self->hwnd=hwnd;
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,(LONG_PTR)self);
    }
    else
    {
        self=(Object3Window*)GetWindowLongPtrW(hwnd,GWLP_USERDATA);
    }
    if(self!=NULL)
    {
        return self->HandleMessage(message,wparam,lparam);
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
LRESULT Object3Window::HandleMessage(UINT message,WPARAM wparam,LPARAM lparam)
{
    switch(message)
    {
        case WM_SHOW_GRAPH:
        {
            return ReadClipboard();
        }
        case WM_SIZE:
        {
            InvalidateRect(hwnd,NULL,TRUE);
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
int Object3Window::ReadClipboard()
{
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
        return 0;
    }
    HANDLE mem=GetClipboardData(CF_TEXT);
    if(mem==NULL)
    {
        CloseClipboard();
        return 0;
    }
    const char* text=(const char*)GlobalLock(mem);
    std::vector<double> values;
    const char* p=text;
    while(*p!=0)
    {
        char* end;
        double value=strtod(p,&end);
        if(end==p)
        {
            p++;
            continue;
        }
        values.push_back(value);
        p=end;
    }
    GlobalUnlock(mem);
    CloseClipboard();
    data.swap(values);
    wchar_t title[64];
    _snwprintf(title,64,L"Object3 - graphic (n = %d)",(int)data.size());
    title[63]=0;
    SetWindowTextW(hwnd,title);
    InvalidateRect(hwnd,NULL,TRUE);
    return (int)data.size();
}
void Object3Window::OnPaint()
{
    PAINTSTRUCT ps;
    HDC hdc=BeginPaint(hwnd,&ps);
    RECT rc;
    GetClientRect(hwnd,&rc);
    FillRect(hdc,&rc,(HBRUSH)GetStockObject(WHITE_BRUSH));
    if(data.empty())
    {
        SetBkMode(hdc,TRANSPARENT);
        HGDIOBJ oldFont=SelectObject(hdc,GetStockObject(DEFAULT_GUI_FONT));
        const wchar_t* hint=L"Waiting for buffer...";
        TextOutW(hdc,10,10,hint,(int)wcslen(hint));
        SelectObject(hdc,oldFont);
    }
    else
    {
        DrawGraph(hdc,rc);
    }
    EndPaint(hwnd,&ps);
}
static double NiceStep(double range,int ticks)
{
    double raw=range/ticks;
    double magnitude=pow(10.0,floor(log10(raw)));
    double normalized=raw/magnitude;
    double nice;
    if(normalized<1.5)
    {
        nice=1;
    }
    else if(normalized<3.5)
    {
        nice=2;
    }
    else if(normalized<7.5)
    {
        nice=5;
    }
    else
    {
        nice=10;
    }
    return nice*magnitude;
}
void Object3Window::DrawGraph(HDC hdc,RECT rc)
{
    const int left=70;
    const int right=30;
    const int top=30;
    const int bottom=45;
    int plotW=rc.right-left-right;
    int plotH=rc.bottom-top-bottom;
    if(plotW<60 || plotH<60)
    {
        return;
    }
    int n=(int)data.size();
    double xMin=0;
    double xMax=(n>1)?(n-1):1;
    double yMin=data[0];
    double yMax=data[0];
    for(int i=1;i<n;i++)
    {
        if(data[i]<yMin)
        {
            yMin=data[i];
        }
        if(data[i]>yMax)
        {
            yMax=data[i];
        }
    }
    if(yMax-yMin<1e-9)
    {
        yMin-=1;
        yMax+=1;
    }
    double pad=(yMax-yMin)*0.05;
    yMin-=pad;
    yMax+=pad;
    auto X=[=](double x){return left+(int)((x-xMin)/(xMax-xMin)*plotW+0.5);};
    auto Y=[=](double y){return top+plotH-(int)((y-yMin)/(yMax-yMin)*plotH+0.5);};
    int axisY=(yMin<=0 && yMax>=0)?Y(0):top+plotH;
    int axisX=left;
    SetBkMode(hdc,TRANSPARENT);
    HGDIOBJ oldFont=SelectObject(hdc,GetStockObject(DEFAULT_GUI_FONT));
    HPEN gridPen=CreatePen(PS_SOLID,1,RGB(225,225,225));
    HPEN oldPen=(HPEN)SelectObject(hdc,gridPen);
    char text[32];
    double stepX=NiceStep(xMax-xMin,10);
    SetTextAlign(hdc,TA_CENTER|TA_TOP);
    for(int k=(int)ceil(xMin/stepX);k*stepX<=xMax+stepX*1e-6;k++)
    {
        double x=k*stepX;
        int px=X(x);
        MoveToEx(hdc,px,top,NULL);
        LineTo(hdc,px,top+plotH);
        int length=sprintf(text,"%g",x);
        TextOutA(hdc,px,axisY+4,text,length);
    }
    double stepY=NiceStep(yMax-yMin,8);
    SetTextAlign(hdc,TA_RIGHT|TA_TOP);
    for(int k=(int)ceil(yMin/stepY);k*stepY<=yMax+stepY*1e-6;k++)
    {
        double y=k*stepY;
        int py=Y(y);
        MoveToEx(hdc,left,py,NULL);
        LineTo(hdc,left+plotW,py);
        int length=sprintf(text,"%g",y);
        TextOutA(hdc,axisX-6,py-7,text,length);
    }
    HPEN axisPen=CreatePen(PS_SOLID,2,RGB(0,0,0));
    SelectObject(hdc,axisPen);
    MoveToEx(hdc,left,axisY,NULL);
    LineTo(hdc,left+plotW,axisY);
    MoveToEx(hdc,axisX,top,NULL);
    LineTo(hdc,axisX,top+plotH);
    SetTextAlign(hdc,TA_LEFT|TA_TOP);
    TextOutA(hdc,left+plotW+6,axisY-7,"x",1);
    TextOutA(hdc,axisX+6,top-20,"y",1);
    HPEN linePen=CreatePen(PS_SOLID,2,RGB(0,0,200));
    SelectObject(hdc,linePen);
    MoveToEx(hdc,X(0),Y(data[0]),NULL);
    for(int i=1;i<n;i++)
    {
        LineTo(hdc,X(i),Y(data[i]));
    }
    if(n<=60)
    {
        HBRUSH oldBrush=(HBRUSH)SelectObject(hdc,GetStockObject(WHITE_BRUSH));
        for(int i=0;i<n;i++)
        {
            Ellipse(hdc,X(i)-3,Y(data[i])-3,X(i)+4,Y(data[i])+4);
        }
        SelectObject(hdc,oldBrush);
    }
    SelectObject(hdc,oldPen);
    SelectObject(hdc,oldFont);
    DeleteObject(gridPen);
    DeleteObject(axisPen);
    DeleteObject(linePen);
}
