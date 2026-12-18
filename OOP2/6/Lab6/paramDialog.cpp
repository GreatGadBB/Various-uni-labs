#include <windows.h>
#include <cstdlib>
#include <cwchar>
#include "paramDialog.h"
const int ID_EDIT_N=10;
const int ID_EDIT_MIN=11;
const int ID_EDIT_MAX=12;
ParamDialog::ParamDialog()
{
    hwnd=NULL;
    owner=NULL;
    editN=NULL;
    editMin=NULL;
    editMax=NULL;
}
void ParamDialog::Open(HWND owner,std::function<void(int,double,double)> onOk)
{
    if(hwnd!=NULL)
    {
        SetForegroundWindow(hwnd);
        return;
    }
    this->owner=owner;
    this->onOk=onOk;
    HINSTANCE hInstance=GetModuleHandleW(NULL);
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=L"ParamDialogWindow";
    wc.hCursor=LoadCursorW(NULL,(LPCWSTR)IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);
    RegisterClassW(&wc);
    RECT r;
    GetWindowRect(owner,&r);
    int w=320;
    int h=225;
    int x=r.left+((r.right-r.left)-w)/2;
    int y=r.top+((r.bottom-r.top)-h)/2;
    CreateWindowExW(WS_EX_DLGMODALFRAME,L"ParamDialogWindow",L"Options",WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_VISIBLE,x,y,w,h,owner,NULL,hInstance,this);
    if(hwnd!=NULL)
    {
        EnableWindow(owner,FALSE);
    }
}
bool ParamDialog::ProcessMessage(MSG* msg)
{
    return hwnd!=NULL && IsDialogMessageW(hwnd,msg);
}
LRESULT CALLBACK ParamDialog::WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam)
{
    ParamDialog* self;
    if(message==WM_NCCREATE)
    {
        self=(ParamDialog*)((CREATESTRUCTW*)lparam)->lpCreateParams;
        self->hwnd=hwnd;
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,(LONG_PTR)self);
    }
    else
    {
        self=(ParamDialog*)GetWindowLongPtrW(hwnd,GWLP_USERDATA);
    }
    if(message==WM_NCDESTROY && self!=NULL)
    {
        self->hwnd=NULL;
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);
        return DefWindowProcW(hwnd,message,wparam,lparam);
    }
    if(self!=NULL)
    {
        return self->HandleMessage(message,wparam,lparam);
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
LRESULT ParamDialog::HandleMessage(UINT message,WPARAM wparam,LPARAM lparam)
{
    switch(message)
    {
        case WM_CREATE:
        {
            OnCreate();
            return 0;
        }
        case WM_COMMAND:
        {
            OnCommand(LOWORD(wparam));
            return 0;
        }
        case WM_CLOSE:
        {
            Close();
            return 0;
        }
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
void ParamDialog::OnCreate()
{
    HINSTANCE hInstance=GetModuleHandleW(NULL);
    HGDIOBJ font=GetStockObject(DEFAULT_GUI_FONT);
    const wchar_t* labels[3]={L"Amount n:",L"Min:",L"Max:"};
    const wchar_t* defaults[3]={L"20",L"-10",L"10"};
    HWND* edits[3]={&editN,&editMin,&editMax};
    for(int i=0;i<3;i++)
    {
        HWND label=CreateWindowExW(0,L"STATIC",labels[i],WS_CHILD|WS_VISIBLE,15,20+i*35,130,20,hwnd,NULL,hInstance,NULL);
        SendMessageW(label,WM_SETFONT,(WPARAM)font,TRUE);
        *edits[i]=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",defaults[i],WS_CHILD|WS_VISIBLE|WS_TABSTOP|ES_AUTOHSCROLL,150,17+i*35,130,24,hwnd,(HMENU)(INT_PTR)(ID_EDIT_N+i),hInstance,NULL);
        SendMessageW(*edits[i],WM_SETFONT,(WPARAM)font,TRUE);
    }
    HWND ok=CreateWindowExW(0,L"BUTTON",L"Yes",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON,40,125,100,30,hwnd,(HMENU)(INT_PTR)IDOK,hInstance,NULL);
    HWND cancel=CreateWindowExW(0,L"BUTTON",L"Cancel",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_PUSHBUTTON,165,125,100,30,hwnd,(HMENU)(INT_PTR)IDCANCEL,hInstance,NULL);
    SendMessageW(ok,WM_SETFONT,(WPARAM)font,TRUE);
    SendMessageW(cancel,WM_SETFONT,(WPARAM)font,TRUE);
    SetFocus(editN);
    SendMessageW(editN,EM_SETSEL,0,-1);
}
void ParamDialog::OnCommand(int id)
{
    if(id==IDOK)
    {
        OnOk();
    }
    else if(id==IDCANCEL)
    {
        Close();
    }
}
bool ParamDialog::ReadNumber(HWND edit,double* value)
{
    wchar_t text[64];
    GetWindowTextW(edit,text,64);
    for(int i=0;text[i]!=0;i++)
    {
        if(text[i]==L',')
        {
            text[i]=L'.';
        }
    }
    wchar_t* end;
    *value=wcstod(text,&end);
    if(end==text)
    {
        return false;
    }
    while(*end==L' ')
    {
        end++;
    }
    return *end==0;
}
void ParamDialog::OnOk()
{
    double n;
    double Min;
    double Max;
    if(!ReadNumber(editN,&n) || n!=(int)n || n<1 || n>10000)
    {
        MessageBoxW(hwnd,L"n must be number 1 to 10000",L"Error",MB_OK|MB_ICONWARNING);
        SetFocus(editN);
        return;
    }
    if(!ReadNumber(editMin,&Min))
    {
        MessageBoxW(hwnd,L"Min must be a number",L"Error",MB_OK|MB_ICONWARNING);
        SetFocus(editMin);
        return;
    }
    if(!ReadNumber(editMax,&Max))
    {
        MessageBoxW(hwnd,L"Max must be a number",L"Error",MB_OK|MB_ICONWARNING);
        SetFocus(editMax);
        return;
    }
    if(Min>=Max)
    {
        MessageBoxW(hwnd,L"Min must be less than Max",L"Error",MB_OK|MB_ICONWARNING);
        SetFocus(editMin);
        return;
    }
    Close();
    if(onOk)
    {
        onOk((int)n,Min,Max);
    }
}
void ParamDialog::Close()
{

    EnableWindow(owner,TRUE);
    DestroyWindow(hwnd);
}
