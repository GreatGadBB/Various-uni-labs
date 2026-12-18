#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include "mainWindow.h"
#include "myEditor.h"
#pragma comment(lib,"comctl32.lib")
#pragma comment(lib,"comdlg32.lib")
#pragma comment(lib,"gdi32.lib")
#pragma comment(lib,"user32.lib")
// єдиний екземпляр редактора (Singleton Меєрса)
static MyEditor& editor=MyEditor::Instance();
MainWindow::MainWindow()
{
    hwnd=NULL;
    toolbar=NULL;
    // події від таблиці: виділення рядка підсвічує фігуру, видалення рядка видаляє фігуру
    table.SetOnSelect([this](int index)
    {
        editor.Select(index);
        InvalidateRect(hwnd,NULL,FALSE);
    });
    table.SetOnDelete([this](int index)
    {
        editor.Remove(index);
        UpdateTable();
        InvalidateRect(hwnd,NULL,FALSE);
    });
}
bool MainWindow::Create(HINSTANCE hInstance,int nCmdShow)
{
    INITCOMMONCONTROLSEX icc={sizeof(icc),ICC_BAR_CLASSES};
    InitCommonControlsEx(&icc);
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=L"PaintWindow5";
    wc.hCursor=LoadCursorW(NULL,(LPCWSTR)IDC_ARROW);
    RegisterClassW(&wc);
    hwnd=CreateWindowExW(0,L"PaintWindow5",L"Lab5",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,300,150,600,400,NULL,NULL,hInstance,this);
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
            OnDestroy();
            return 0;
        }
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
void MainWindow::OnCreate()
{
    CreateMenus();
    CreateToolbar();
    SetCurrentObject(editor.GetCurrent());
}
void MainWindow::OnSize()
{
    if(toolbar!=NULL)
    {
        SendMessageW(toolbar,TB_AUTOSIZE,0,0);
    }
}
void MainWindow::OnDestroy()
{
    // вікно таблиці закривається разом з програмою
    table.Close();
    PostQuitMessage(0);
}
void MainWindow::CreateMenus()
{
    HMENU MainMenu=CreateMenu();
    HMENU FileMenu=CreateMenu();
    HMENU ObjectMenu=CreateMenu();
    HMENU HelpMenu=CreateMenu();
    AppendMenuW(FileMenu,MF_STRING,ID_OPEN,L"Відкрити...");
    AppendMenuW(FileMenu,MF_STRING,ID_SAVE,L"Зберегти...");
    AppendMenuW(FileMenu,MF_SEPARATOR,0,NULL);
    AppendMenuW(FileMenu,MF_STRING,ID_TABLE,L"Таблиця об’єктів");
    AppendMenuW(FileMenu,MF_SEPARATOR,0,NULL);
    AppendMenuW(FileMenu,MF_STRING,ID_EXIT,L"Вийти");
    for(int i=0;i<editor.TypeCount();i++)
    {
        AppendMenuW(ObjectMenu,MF_STRING,FIRST_SHAPE_ID+i,editor.TypeName(i));
    }
    AppendMenuW(HelpMenu,MF_STRING,ID_ABOUT,L"Про програму");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)FileMenu,L"Файл");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)ObjectMenu,L"Об’єкти");
    AppendMenuW(MainMenu,MF_POPUP,(UINT_PTR)HelpMenu,L"Довідка");
    SetMenu(hwnd,MainMenu);
}
HIMAGELIST MainWindow::CreateIcons()
{
    const COLORREF transparent=RGB(255,0,255);
    int n=editor.TypeCount();
    HIMAGELIST list=ImageList_Create(24,24,ILC_COLOR24|ILC_MASK,n,0);
    HDC screen=GetDC(NULL);
    HDC mem=CreateCompatibleDC(screen);
    HBRUSH background=CreateSolidBrush(transparent);
    RECT rc={0,0,24,24};
    for(int i=0;i<n;i++)
    {
        HBITMAP bmp=CreateCompatibleBitmap(screen,24,24);
        HBITMAP oldBmp=(HBITMAP)SelectObject(mem,bmp);
        FillRect(mem,&rc,background);
        editor.ShowTypeIcon(i,mem);
        SelectObject(mem,oldBmp);
        ImageList_AddMasked(list,bmp,transparent);
        DeleteObject(bmp);
    }
    DeleteObject(background);
    DeleteDC(mem);
    ReleaseDC(NULL,screen);
    return list;
}
void MainWindow::CreateToolbar()
{
    HINSTANCE hInstance=GetModuleHandleW(NULL);
    toolbar=CreateWindowExW(0,TOOLBARCLASSNAMEW,NULL,WS_CHILD|WS_VISIBLE|CCS_TOP|TBSTYLE_FLAT|TBSTYLE_TOOLTIPS,0,0,0,0,hwnd,(HMENU)ID_TOOLBAR,hInstance,NULL);
    SendMessageW(toolbar,TB_SETUNICODEFORMAT,TRUE,0);
    SendMessageW(toolbar,TB_BUTTONSTRUCTSIZE,sizeof(TBBUTTON),0);
    SendMessageW(toolbar,TB_SETIMAGELIST,0,(LPARAM)CreateIcons());
    for(int i=0;i<editor.TypeCount();i++)
    {
        TBBUTTON button={};
        button.iBitmap=i;
        button.idCommand=FIRST_SHAPE_ID+i;
        button.fsState=TBSTATE_ENABLED;
        button.fsStyle=TBSTYLE_CHECKGROUP;
        SendMessageW(toolbar,TB_ADDBUTTONS,1,(LPARAM)&button);
    }
    SendMessageW(toolbar,TB_AUTOSIZE,0,0);
}
void MainWindow::SetCurrentObject(int index)
{
    editor.SetCurrent(index);
    for(int i=0;i<editor.TypeCount();i++)
    {
        SendMessageW(toolbar,TB_CHECKBUTTON,FIRST_SHAPE_ID+i,MAKELONG(i==index,0));
    }
}
// повністю перебудовує таблицю за поточним станом редактора
void MainWindow::UpdateTable()
{
    if(!table.IsOpen())
    {
        return;
    }
    table.Clear();
    for(int i=0;i<editor.ObjectCount();i++)
    {
        int x1;
        int y1;
        int x2;
        int y2;
        editor.ObjectPoints(i,&x1,&y1,&x2,&y2);
        table.AddRow(editor.ObjectName(i),x1,y1,x2,y2);
    }
    table.SelectRow(editor.GetSelected());
}
void MainWindow::OnToggleTable()
{
    if(table.IsOpen())
    {
        table.Close();
    }
    else
    {
        table.Open(hwnd);
        UpdateTable();
    }
}
void MainWindow::OnSaveFile()
{
    wchar_t path[MAX_PATH]=L"objects.csv";
    OPENFILENAMEW ofn={};
    ofn.lStructSize=sizeof(ofn);
    ofn.hwndOwner=hwnd;
    ofn.lpstrFilter=L"CSV (*.csv)\0*.csv\0Усі файли (*.*)\0*.*\0";
    ofn.lpstrFile=path;
    ofn.nMaxFile=MAX_PATH;
    ofn.lpstrDefExt=L"csv";
    ofn.Flags=OFN_OVERWRITEPROMPT;
    if(GetSaveFileNameW(&ofn))
    {
        if(!editor.Save(path))
        {
            MessageBoxW(hwnd,L"Не вдалося записати файл",L"Помилка",MB_OK|MB_ICONERROR);
        }
    }
}
void MainWindow::OnOpenFile()
{
    wchar_t path[MAX_PATH]=L"";
    OPENFILENAMEW ofn={};
    ofn.lStructSize=sizeof(ofn);
    ofn.hwndOwner=hwnd;
    ofn.lpstrFilter=L"CSV (*.csv)\0*.csv\0Усі файли (*.*)\0*.*\0";
    ofn.lpstrFile=path;
    ofn.nMaxFile=MAX_PATH;
    ofn.Flags=OFN_FILEMUSTEXIST;
    if(GetOpenFileNameW(&ofn))
    {
        if(editor.Load(path))
        {
            UpdateTable();
            InvalidateRect(hwnd,NULL,FALSE);
        }
        else
        {
            MessageBoxW(hwnd,L"Не вдалося прочитати файл",L"Помилка",MB_OK|MB_ICONERROR);
        }
    }
}
void MainWindow::OnCommand(int id)
{
    if(id>=FIRST_SHAPE_ID && id<FIRST_SHAPE_ID+editor.TypeCount())
    {
        SetCurrentObject(id-FIRST_SHAPE_ID);
    }
    else if(id==ID_TABLE)
    {
        OnToggleTable();
    }
    else if(id==ID_OPEN)
    {
        OnOpenFile();
    }
    else if(id==ID_SAVE)
    {
        OnSaveFile();
    }
    else if(id==ID_EXIT)
    {
        DestroyWindow(hwnd);
    }
    else if(id==ID_ABOUT)
    {
        MessageBoxW(hwnd,L"Лабораторна робота №5\nГрафічний редактор об’єктів",L"Довідка",MB_OK);
    }
}
void MainWindow::OnInitMenuPopup(HMENU menu)
{
    for(int i=0;i<editor.TypeCount();i++)
    {
        CheckMenuItem(menu,FIRST_SHAPE_ID+i,MF_BYCOMMAND|(i==editor.GetCurrent()?MF_CHECKED:MF_UNCHECKED));
    }
    CheckMenuItem(menu,ID_TABLE,MF_BYCOMMAND|(table.IsOpen()?MF_CHECKED:MF_UNCHECKED));
}
LRESULT MainWindow::OnNotify(LPARAM lparam)
{
    NMHDR* header=(NMHDR*)lparam;
    if(header->code==TTN_GETDISPINFOW)
    {
        NMTTDISPINFOW* info=(NMTTDISPINFOW*)lparam;
        int index=(int)info->hdr.idFrom-FIRST_SHAPE_ID;
        if(index>=0 && index<editor.TypeCount())
        {
            info->lpszText=(LPWSTR)editor.TypeName(index);
        }
    }
    return 0;
}
void MainWindow::OnLButtonDown(int x,int y)
{
    editor.OnLButtonDown(x,y);
    SetCapture(hwnd);
}
void MainWindow::OnMouseMove(int x,int y)
{
    if(editor.IsDrawing())
    {
        editor.OnMouseMove(x,y);
        InvalidateRect(hwnd,NULL,FALSE);
    }
}
void MainWindow::OnLButtonUp(int x,int y)
{
    if(!editor.IsDrawing())
    {
        return;
    }
    ReleaseCapture();
    if(editor.OnLButtonUp(x,y))
    {
        UpdateTable();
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
        editor.OnPaint(mem);
        BitBlt(hdc,0,0,rc.right,rc.bottom,mem,0,0,SRCCOPY);
        SelectObject(mem,oldBmp);
        DeleteObject(bmp);
        DeleteDC(mem);
    }
    EndPaint(hwnd,&ps);
}
