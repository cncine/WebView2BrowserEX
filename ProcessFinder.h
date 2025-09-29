#pragma once

#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <vector>
#include <string>
class ProcessEnumerator {
public:
    static std::vector<DWORD> GetPIDsByProcessName(const std::wstring& processName) {
        std::vector<DWORD> pids;
    
        // 创建进程快照
        HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hSnapshot == INVALID_HANDLE_VALUE) {
            return pids;
        }
    
        PROCESSENTRY32W pe32;
        pe32.dwSize = sizeof(PROCESSENTRY32W);
    
        // 遍历进程列表
        if (Process32FirstW(hSnapshot, &pe32)) {
            do {
                // 比较进程名
                if (processName == pe32.szExeFile) {
                    pids.push_back(pe32.th32ProcessID);
                }
            } while (Process32NextW(hSnapshot, &pe32));
        }
    
        CloseHandle(hSnapshot);
        return pids;
    }

    typedef struct tagWNDINFO
    {
	    DWORD dwProcessId;
	    HWND hWnd;
    } WNDINFO, *LPWNDINFO;
    //枚举窗口过程
    static BOOL CALLBACK EnumProc(HWND hWnd, LPARAM lParam)
    {
	    DWORD dwProcessId;
	    GetWindowThreadProcessId(hWnd, &dwProcessId);
	    LPWNDINFO pInfo = (LPWNDINFO)lParam;

	    if (dwProcessId == pInfo->dwProcessId)
	    {
		    pInfo->hWnd = hWnd;
		    return FALSE;
	    }
	    return TRUE;
    }
    //获取主窗口句柄
    static HWND GetProcessMainWnd(DWORD dwProcessId)
    {
	    WNDINFO wi;
	    wi.dwProcessId = dwProcessId;
	    wi.hWnd = NULL;
	    EnumWindows(EnumProc, (LPARAM)&wi);
	    return wi.hWnd;
    }
    static std::wstring get_filename(const std::wstring& path) {
        // 查找最后一个路径分隔符
        size_t last_slash = path.find_last_of(L"\\/");
        if (last_slash != std::wstring::npos) {
            return path.substr(last_slash + 1);
        }
        return path; // 如果没有路径分隔符，返回原字符串
    }
    static bool ActivateWindowEx(HWND hWnd)
    {
        if (hWnd == NULL || !IsWindow(hWnd))
            return false;
    
        // 如果窗口最小化，先恢复
        if (IsIconic(hWnd))
            ShowWindow(hWnd, SW_RESTORE);
    
        // 将窗口置顶
        SetWindowPos(hWnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    
        // 激活窗口
        return SetForegroundWindow(hWnd);
    }
};