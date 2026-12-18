#include <windows.h>
#include "object2Window.h"
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
)
{
    Object2Window window;
    if(!window.Create(hInstance,nCmdShow))
    {
        return 0;
    }
    MSG msg={};
    while(GetMessageW(&msg,NULL,0,0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
