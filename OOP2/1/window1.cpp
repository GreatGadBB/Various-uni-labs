#include "window1.h"
const int IDCancel=2;
const int IDOkay=3;
HWND listbox;
HWND addText1;
LRESULT CALLBACK W1Proc(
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
                int selected=(int)SendMessageW(listbox,LB_GETCURSEL,0,0);
                if(selected==LB_ERR)
                {
                    return 0;
                }
                wchar_t newText[256];
                SendMessageW(listbox,LB_GETTEXT,selected,(LPARAM)newText);
                SetWindowTextW(addText1,newText);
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
void work1(HWND mainHwnd,HWND text)
{
    addText1=text;
    HINSTANCE hInstance = GetModuleHandleW(NULL);
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=W1Proc;
    wc.lpszClassName=L"MainW1Window";
    RegisterClassW(&wc);
    HWND B1hwnd = CreateWindowExW(0,L"MainW1Window",L"Blobra pigusha",WS_VISIBLE|WS_OVERLAPPEDWINDOW,135,50,400,300,mainHwnd,NULL,hInstance,NULL);
    listbox = CreateWindowExW(0,L"LISTBOX",L"Yo",WS_VISIBLE|WS_CHILD|LBS_STANDARD,50,30,150,100,B1hwnd,NULL,hInstance,NULL);
    HWND btnquit = CreateWindowExW(0,L"BUTTON",L"Quit",WS_VISIBLE|WS_CHILD,100,200,100,40,B1hwnd,(HMENU)IDCancel,hInstance,NULL);
    HWND btnokay = CreateWindowExW(0,L"BUTTON",L"Okay",WS_VISIBLE|WS_CHILD,300,200,100,40,B1hwnd,(HMENU)IDOkay,hInstance,NULL);
    SendMessageW(listbox,LB_ADDSTRING,0,(LPARAM)L"IPZ-21");
    SendMessageW(listbox,LB_ADDSTRING,0,(LPARAM)L"IPZ-22");
    SendMessageW(listbox,LB_ADDSTRING,0,(LPARAM)L"IPZ-23");
}