#include <windows.h>
#include "mainWindow.h"
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
)
{
    MainWindow window;
    if(!window.Create(hInstance,nCmdShow))
    {
        return 0;
    }
    MSG msg={};
    while(GetMessageW(&msg,NULL,0,0))
    {
        if(window.PreTranslate(&msg))
        {
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
