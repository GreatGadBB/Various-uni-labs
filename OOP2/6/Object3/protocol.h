#pragma once
#include <windows.h>
const wchar_t* const OBJECT2_CLASS=L"Lab6Object2Window";
const wchar_t* const OBJECT3_CLASS=L"Lab6Object3Window";
const wchar_t* const OBJECT2_EXE=L"Object2.exe";
const wchar_t* const OBJECT3_EXE=L"Object3.exe";
const DWORD CMD_GENERATE=1;
const UINT WM_SHOW_GRAPH=WM_APP+1;
struct GenerateParams
{
    int n;
    double Min;
    double Max;
};
