#pragma once
#include <windows.h>
#include <commctrl.h>
#include <functional>
// Вікно таблиці графічних об'єктів (немодальне).
// Модуль не залежить від інших файлів проєкту: про події (вибір рядка, видалення)
// він повідомляє клієнта через callback-функції.
class MyTable
{
    public:
        MyTable();
        ~MyTable();
        void Open(HWND owner);
        void Close();
        bool IsOpen();
        void Clear();
        void AddRow(const wchar_t* name,int x1,int y1,int x2,int y2);
        void SelectRow(int index);
        void SetOnSelect(std::function<void(int)> callback);
        void SetOnDelete(std::function<void(int)> callback);
    private:
        HWND hwnd;
        HWND list;
        HWND button;
        bool updating;
        std::function<void(int)> onSelect;
        std::function<void(int)> onDelete;
        static LRESULT CALLBACK WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam);
        LRESULT HandleMessage(UINT message,WPARAM wparam,LPARAM lparam);
        void OnCreate();
        void OnSize();
        void OnCommand(int id);
        LRESULT OnNotify(LPARAM lparam);
        int GetSelectedRow();
        void DeleteSelected();
};
