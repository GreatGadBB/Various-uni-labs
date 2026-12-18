#include <windows.h>
#include <cwchar>
#include <cstdio>
#include "mainWindow.h"
#include "protocol.h"
const int TOP_HEIGHT=210;
MainWindow::MainWindow()
{
    hwnd=NULL;
    status=NULL;
    n=0;
    Min=0;
    Max=0;
}
bool MainWindow::Create(HINSTANCE hInstance,int nCmdShow)
{
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=L"Lab6Window";
    wc.hCursor=LoadCursorW(NULL,(LPCWSTR)IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);
    RegisterClassW(&wc);
    RECT area;
    SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);
    hwnd=CreateWindowExW(0,L"Lab6Window",L"Lab6 - Manager",WS_OVERLAPPEDWINDOW,area.left,area.top,area.right-area.left,TOP_HEIGHT,NULL,NULL,hInstance,this);
    if(hwnd==NULL)
    {
        return false;
    }
    ShowWindow(hwnd,nCmdShow);
    return true;
}
bool MainWindow::PreTranslate(MSG* msg)
{
    return dialog.ProcessMessage(msg);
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
        case WM_RUN_WORK:
        {
            OnRunWork();
            return 0;
        }
        case WM_DESTROY:
        {
            OnDestroy();
            return 0;
        }
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
void MainWindow::OnCreate()
{
    HMENU MainMenu=CreateMenu();
    HMENU FileMenu=CreateMenu();
    HMENU WorkMenu=CreateMenu();
    AppendMenuW(FileMenu,MF_STRING,ID_EXIT,L"Exit");
    AppendMenuW(WorkMenu,MF_STRING,ID_RUN,L"Do...");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)FileMenu,L"File");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)WorkMenu,L"Work");
    SetMenu(hwnd,MainMenu);
    status=CreateWindowExW(0,L"STATIC",L"",WS_CHILD|WS_VISIBLE,15,15,400,100,hwnd,NULL,GetModuleHandleW(NULL),NULL);
    SendMessageW(status,WM_SETFONT,(WPARAM)GetStockObject(DEFAULT_GUI_FONT),TRUE);
    SetStatus(L"Choose 'Work → Do...'");
}
void MainWindow::OnSize()
{
    if(status!=NULL)
    {
        RECT rc;
        GetClientRect(hwnd,&rc);
        MoveWindow(status,15,15,rc.right-30,rc.bottom-30,TRUE);
    }
}
void MainWindow::SetStatus(const wchar_t* text)
{
    SetWindowTextW(status,text);
}
void MainWindow::OnCommand(int id)
{
    if(id==ID_RUN)
    {
        dialog.Open(hwnd,[this](int n,double Min,double Max)
        {
            this->n=n;
            this->Min=Min;
            this->Max=Max;
            PostMessageW(hwnd,WM_RUN_WORK,0,0);
        });
    }
    else if(id==ID_EXIT)
    {
        DestroyWindow(hwnd);
    }
}
HWND MainWindow::FindOrStart(const wchar_t* className,const wchar_t* exeName)
{
    HWND found=FindWindowW(className,NULL);
    if(found!=NULL)
    {
        return found;
    }
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(NULL,path,MAX_PATH);
    wchar_t* slash=wcsrchr(path,L'\\');
    if(slash==NULL)
    {
        return NULL;
    }
    lstrcpynW(slash+1,exeName,(int)(MAX_PATH-(slash+1-path)));
    STARTUPINFOW si={};
    si.cb=sizeof(si);
    PROCESS_INFORMATION pi={};
    if(!CreateProcessW(path,NULL,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi))
    {
        return NULL;
    }
    WaitForInputIdle(pi.hProcess,5000);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    for(int i=0;i<100;i++)
    {
        found=FindWindowW(className,NULL);
        if(found!=NULL)
        {
            return found;
        }
        Sleep(50);
    }
    return NULL;
}
void MainWindow::ArrangeWindows(HWND object2,HWND object3)
{
    RECT area;
    SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);
    int W=area.right-area.left;
    int H=area.bottom-area.top;
    HWND windows[3]={hwnd,object2,object3};
    for(int i=0;i<3;i++)
    {
        if(IsIconic(windows[i]) || IsZoomed(windows[i]))
        {
            ShowWindow(windows[i],SW_SHOWNORMAL);
        }
    }
    SetWindowPos(hwnd,NULL,area.left,area.top,W,TOP_HEIGHT,SWP_NOZORDER);
    SetWindowPos(object2,HWND_TOP,area.left,area.top+TOP_HEIGHT,W/2,H-TOP_HEIGHT,SWP_SHOWWINDOW);
    SetWindowPos(object3,HWND_TOP,area.left+W/2,area.top+TOP_HEIGHT,W-W/2,H-TOP_HEIGHT,SWP_SHOWWINDOW);
}
void MainWindow::OnRunWork()
{
    HWND object2=FindOrStart(OBJECT2_CLASS,OBJECT2_EXE);
    HWND object3=FindOrStart(OBJECT3_CLASS,OBJECT3_EXE);
    if(object2==NULL || object3==NULL)
    {
        MessageBoxW(hwnd,L"Couldn't start Object2 or Object3.\nCheck if Object2.exe and Object3.exe are in one folder with Lab6.exe",L"Error",MB_OK|MB_ICONERROR);
        return;
    }
    ArrangeWindows(object2,object3);
    GenerateParams params={n,Min,Max};
    COPYDATASTRUCT cds={};
    cds.dwData=CMD_GENERATE;
    cds.cbData=sizeof(params);
    cds.lpData=&params;
    DWORD_PTR result=0;
    if(!SendMessageTimeoutW(object2,WM_COPYDATA,(WPARAM)hwnd,(LPARAM)&cds,SMTO_ABORTIFHUNG,5000,&result) || result==0)
    {
        MessageBoxW(hwnd,L"Object2 didn't work",L"Error",MB_OK|MB_ICONERROR);
        return;
    }
    // 2) Object2 вже записав числа в буфер обміну: просимо Object3 їх прочитати (число n передаємо в wParam)
    result=0;
    if(!SendMessageTimeoutW(object3,WM_SHOW_GRAPH,(WPARAM)n,0,SMTO_ABORTIFHUNG,5000,&result) || (int)result!=n)
    {
        MessageBoxW(hwnd,L"Object3 couldn't read data from buffer",L"Error",MB_OK|MB_ICONERROR);
        return;
    }
    wchar_t text[256];
    _snwprintf(text,256,L"Done: n = %d, Min = %g, Max = %g\nObject2 created and shown vector from buffer.\nObject3 read buffer and built graphic.\nPossible to choose «Work → Do...» again.",n,Min,Max);
    text[255]=0;
    SetStatus(text);
}
void MainWindow::CloseProgram(const wchar_t* className)
{
    HWND program=FindWindowW(className,NULL);
    if(program!=NULL)
    {
        PostMessageW(program,WM_CLOSE,0,0);
    }
}
void MainWindow::OnDestroy()
{
    CloseProgram(OBJECT2_CLASS);
    CloseProgram(OBJECT3_CLASS);
    PostQuitMessage(0);
}
