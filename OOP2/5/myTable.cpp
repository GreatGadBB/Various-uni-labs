#include <windows.h>
#include <commctrl.h>
#include "myTable.h"
#pragma comment(lib,"comctl32.lib")
#pragma comment(lib,"gdi32.lib")
#pragma comment(lib,"user32.lib")
const int ID_LIST=1;
const int ID_DELETE=2;
const int BUTTON_HEIGHT=36;
MyTable::MyTable()
{
    hwnd=NULL;
    list=NULL;
    button=NULL;
    updating=false;
}
MyTable::~MyTable()
{
    Close();
}
void MyTable::SetOnSelect(std::function<void(int)> callback)
{
    onSelect=callback;
}
void MyTable::SetOnDelete(std::function<void(int)> callback)
{
    onDelete=callback;
}
void MyTable::Open(HWND owner)
{
    if(hwnd!=NULL)
    {
        SetForegroundWindow(hwnd);
        return;
    }
    INITCOMMONCONTROLSEX icc={sizeof(icc),ICC_LISTVIEW_CLASSES};
    InitCommonControlsEx(&icc);
    HINSTANCE hInstance=GetModuleHandleW(NULL);
    WNDCLASSW wc={};
    wc.hInstance=hInstance;
    wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=L"MyTableWindow";
    wc.hCursor=LoadCursorW(NULL,(LPCWSTR)IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);
    RegisterClassW(&wc);
    // розташовуємо праворуч від головного вікна, якщо вміщається на екрані
    RECT r;
    GetWindowRect(owner,&r);
    int w=430;
    int h=340;
    int x=r.right+10;
    int screen=GetSystemMetrics(SM_CXSCREEN);
    if(x+w>screen)
    {
        x=screen-w;
    }
    if(x<0)
    {
        x=0;
    }
    CreateWindowExW(0,L"MyTableWindow",L"Таблиця графічних об’єктів",WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_THICKFRAME|WS_VISIBLE,x,r.top,w,h,owner,NULL,hInstance,this);
}
void MyTable::Close()
{
    if(hwnd!=NULL)
    {
        DestroyWindow(hwnd);
    }
}
bool MyTable::IsOpen()
{
    return hwnd!=NULL;
}
LRESULT CALLBACK MyTable::WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam)
{
    MyTable* self;
    if(message==WM_NCCREATE)
    {
        self=(MyTable*)((CREATESTRUCTW*)lparam)->lpCreateParams;
        self->hwnd=hwnd;
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,(LONG_PTR)self);
    }
    else
    {
        self=(MyTable*)GetWindowLongPtrW(hwnd,GWLP_USERDATA);
    }
    if(message==WM_NCDESTROY && self!=NULL)
    {
        self->hwnd=NULL;
        self->list=NULL;
        self->button=NULL;
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);
        return DefWindowProcW(hwnd,message,wparam,lparam);
    }
    if(self!=NULL)
    {
        return self->HandleMessage(message,wparam,lparam);
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
LRESULT MyTable::HandleMessage(UINT message,WPARAM wparam,LPARAM lparam)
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
        case WM_NOTIFY:
        {
            return OnNotify(lparam);
        }
    }
    return DefWindowProcW(hwnd,message,wparam,lparam);
}
void MyTable::OnCreate()
{
    HINSTANCE hInstance=GetModuleHandleW(NULL);
    HGDIOBJ font=GetStockObject(DEFAULT_GUI_FONT);
    list=CreateWindowExW(WS_EX_CLIENTEDGE,WC_LISTVIEWW,L"",WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS,0,0,0,0,hwnd,(HMENU)(INT_PTR)ID_LIST,hInstance,NULL);
    SendMessageW(list,WM_SETFONT,(WPARAM)font,TRUE);
    SendMessageW(list,LVM_SETEXTENDEDLISTVIEWSTYLE,0,LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
    const wchar_t* titles[5]={L"Назва",L"x1",L"y1",L"x2",L"y2"};
    int widths[5]={150,60,60,60,60};
    for(int i=0;i<5;i++)
    {
        LVCOLUMNW column={};
        column.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_SUBITEM;
        column.pszText=(LPWSTR)titles[i];
        column.cx=widths[i];
        column.iSubItem=i;
        SendMessageW(list,LVM_INSERTCOLUMNW,i,(LPARAM)&column);
    }
    button=CreateWindowExW(0,L"BUTTON",L"Видалити вибраний",WS_CHILD|WS_VISIBLE,0,0,0,0,hwnd,(HMENU)(INT_PTR)ID_DELETE,hInstance,NULL);
    SendMessageW(button,WM_SETFONT,(WPARAM)font,TRUE);
}
void MyTable::OnSize()
{
    if(list==NULL || button==NULL)
    {
        return;
    }
    RECT rc;
    GetClientRect(hwnd,&rc);
    MoveWindow(list,0,0,rc.right,rc.bottom-BUTTON_HEIGHT,TRUE);
    MoveWindow(button,6,rc.bottom-BUTTON_HEIGHT+4,rc.right-12,BUTTON_HEIGHT-8,TRUE);
}
void MyTable::OnCommand(int id)
{
    if(id==ID_DELETE)
    {
        DeleteSelected();
    }
}
LRESULT MyTable::OnNotify(LPARAM lparam)
{
    NMHDR* header=(NMHDR*)lparam;
    if(header->hwndFrom!=list)
    {
        return 0;
    }
    if(header->code==LVN_ITEMCHANGED)
    {
        NMLISTVIEW* info=(NMLISTVIEW*)lparam;
        // реагуємо тільки на зміну виділення, зроблену користувачем
        if(!updating && (info->uChanged&LVIF_STATE) && ((info->uOldState^info->uNewState)&LVIS_SELECTED))
        {
            if(onSelect)
            {
                onSelect(GetSelectedRow());
            }
        }
    }
    else if(header->code==LVN_KEYDOWN)
    {
        NMLVKEYDOWN* key=(NMLVKEYDOWN*)lparam;
        if(key->wVKey==VK_DELETE)
        {
            DeleteSelected();
        }
    }
    return 0;
}
int MyTable::GetSelectedRow()
{
    return (int)SendMessageW(list,LVM_GETNEXTITEM,(WPARAM)-1,LVNI_SELECTED);
}
void MyTable::DeleteSelected()
{
    int row=GetSelectedRow();
    if(row>=0 && onDelete)
    {
        onDelete(row);
    }
}
void MyTable::Clear()
{
    if(list==NULL)
    {
        return;
    }
    updating=true;
    SendMessageW(list,LVM_DELETEALLITEMS,0,0);
    updating=false;
}
void MyTable::AddRow(const wchar_t* name,int x1,int y1,int x2,int y2)
{
    if(list==NULL)
    {
        return;
    }
    updating=true;
    LVITEMW item={};
    item.mask=LVIF_TEXT;
    item.iItem=(int)SendMessageW(list,LVM_GETITEMCOUNT,0,0);
    item.iSubItem=0;
    item.pszText=(LPWSTR)name;
    int row=(int)SendMessageW(list,LVM_INSERTITEMW,0,(LPARAM)&item);
    int values[4]={x1,y1,x2,y2};
    for(int i=0;i<4;i++)
    {
        wchar_t text[16];
        wsprintfW(text,L"%d",values[i]);
        LVITEMW sub={};
        sub.iSubItem=i+1;
        sub.pszText=text;
        SendMessageW(list,LVM_SETITEMTEXTW,row,(LPARAM)&sub);
    }
    updating=false;
}
void MyTable::SelectRow(int index)
{
    if(list==NULL)
    {
        return;
    }
    updating=true;
    LVITEMW item={};
    item.stateMask=LVIS_SELECTED|LVIS_FOCUSED;
    item.state=0;
    SendMessageW(list,LVM_SETITEMSTATE,(WPARAM)-1,(LPARAM)&item);
    if(index>=0)
    {
        item.state=LVIS_SELECTED|LVIS_FOCUSED;
        SendMessageW(list,LVM_SETITEMSTATE,index,(LPARAM)&item);
        SendMessageW(list,LVM_ENSUREVISIBLE,index,FALSE);
    }
    updating=false;
}
