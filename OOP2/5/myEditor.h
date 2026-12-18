#pragma once
#include <windows.h>
#include "shape.h"
const int MAX_OBJECTS=120;
// Singleton Меєрса: єдиний екземпляр - статична локальна змінна функції Instance
class MyEditor
{
    public:
        static MyEditor& Instance()
        {
            static MyEditor instance;
            return instance;
        }
        MyEditor(const MyEditor&)=delete;
        MyEditor& operator=(const MyEditor&)=delete;
        int TypeCount();
        const wchar_t* TypeName(int index);
        void ShowTypeIcon(int index,HDC hdc);
        int GetCurrent();
        void SetCurrent(int index);
        bool IsDrawing();
        void OnLButtonDown(int x,int y);
        void OnMouseMove(int x,int y);
        bool OnLButtonUp(int x,int y);
        void OnPaint(HDC hdc);
        int ObjectCount();
        const wchar_t* ObjectName(int index);
        void ObjectPoints(int index,int* x1,int* y1,int* x2,int* y2);
        int GetSelected();
        void Select(int index);
        void Remove(int index);
        void Clear();
        bool Save(const wchar_t* path);
        bool Load(const wchar_t* path);
    private:
        MyEditor();
        ~MyEditor();
        struct Item
        {
            Shape* shape;
            int type;
            int x1;
            int y1;
            int x2;
            int y2;
        };
        Item items[MAX_OBJECTS];
        int ObjectNumber;
        int selected;
        int current;
        bool Drawing;
        int Sx;
        int Sy;
        int Ex;
        int Ey;
        bool Add(int type,int x1,int y1,int x2,int y2);
};
