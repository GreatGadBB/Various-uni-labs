#include "window2.h"
const int IDCancel=2;
const int IDOkay=3;
HWND textbox;
HWND addText2;
LRESULT CALLBACK W2Proc(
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
            if(id==IDCancel)
            {
                DestroyWindow(hwnd);
                return 0;
            }
            if(id==IDOkay)
            {
                wchar_t NewText[256];
                GetWindowTextW(textbox,NewText,256);
                SetWindowTextW(addText2,NewText);
                DestroyWindow(hwnd);
                return 0;
            }
            return 0;
        }
        case WM_DESTROY:
        {
            return 0;
        }
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
void work2(HWND mainHwnd,HWND text)
{
    addText2=text;
    HINSTANCE hInstance = GetModuleHandleW(NULL);
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=W2Proc;
    wc.lpszClassName=L"MainW2Window";
    RegisterClassW(&wc);
    HWND B2hwnd = CreateWindowExW(0,L"MainW2Window",L"Blobra pigusha",WS_VISIBLE|WS_OVERLAPPEDWINDOW,135,50,400,300,mainHwnd,NULL,hInstance,NULL);
    textbox = CreateWindowExW(0,L"EDIT",L"",WS_VISIBLE | WS_CHILD | WS_BORDER,50,30,150,100,B2hwnd,NULL,hInstance,NULL);
    HWND btnquit = CreateWindowExW(0,L"BUTTON",L"Quit",WS_VISIBLE|WS_CHILD,100,200,100,40,B2hwnd,(HMENU)IDCancel,hInstance,NULL);
    HWND btnokay = CreateWindowExW(0,L"BUTTON",L"Okay",WS_VISIBLE|WS_CHILD,300,200,100,40,B2hwnd,(HMENU)IDOkay,hInstance,NULL);
}