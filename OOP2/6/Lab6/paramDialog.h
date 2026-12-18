#pragma once
#include <windows.h>
#include <functional>
class ParamDialog
{
    public:
        ParamDialog();
        void Open(HWND owner,std::function<void(int,double,double)> onOk);
        bool ProcessMessage(MSG* msg);
    private:
        HWND hwnd;
        HWND owner;
        HWND editN;
        HWND editMin;
        HWND editMax;
        std::function<void(int,double,double)> onOk;
        static LRESULT CALLBACK WindowProc(HWND hwnd,UINT message,WPARAM wparam,LPARAM lparam);
        LRESULT HandleMessage(UINT message,WPARAM wparam,LPARAM lparam);
        void OnCreate();
        void OnCommand(int id);
        void OnOk();
        void Close();
        bool ReadNumber(HWND edit,double* value);
};
