#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <string>

struct FirstRunResult
{
    bool accepted = false;
    bool enableAutoStart = true;
    bool enableAutoUpdate = true;
};

namespace FirstRunUI
{
    inline constexpr int ID_EDIT_DISCLAIMER = 2001;
    inline constexpr int ID_CHK_AUTOSTART = 2002;
    inline constexpr int ID_CHK_AUTOUPDATE = 2003;
    inline constexpr int ID_BTN_CONTINUE = 2004;

    struct DialogState
    {
        FirstRunResult result;
        HWND hChkStart = nullptr;
        HWND hChkUpdate = nullptr;
        bool done = false;
    };

    inline LRESULT CALLBACK FirstRunWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        DialogState *state = reinterpret_cast<DialogState *>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));

        switch (msg)
        {
        case WM_CREATE:
        {
            CREATESTRUCTA *cs = reinterpret_cast<CREATESTRUCTA *>(lParam);
            state = reinterpret_cast<DialogState *>(cs->lpCreateParams);
            SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));

            HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);

            HWND hEdit = CreateWindowExA(
                WS_EX_CLIENTEDGE, "EDIT", "",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
                16, 16, 468, 240,
                hwnd, (HMENU)(INT_PTR)ID_EDIT_DISCLAIMER, cs->hInstance, NULL);
            SendMessageA(hEdit, WM_SETFONT, (WPARAM)hFont, TRUE);

            state->hChkStart = CreateWindowExA(
                0, "BUTTON", "Добавить в автозапуск Windows",
                WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                16, 270, 468, 24,
                hwnd, (HMENU)(INT_PTR)ID_CHK_AUTOSTART, cs->hInstance, NULL);
            SendMessageA(state->hChkStart, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessageA(state->hChkStart, BM_SETCHECK, BST_CHECKED, 0);

            state->hChkUpdate = CreateWindowExA(
                0, "BUTTON", "Включить автообновление",
                WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                16, 300, 468, 24,
                hwnd, (HMENU)(INT_PTR)ID_CHK_AUTOUPDATE, cs->hInstance, NULL);
            SendMessageA(state->hChkUpdate, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessageA(state->hChkUpdate, BM_SETCHECK, BST_CHECKED, 0);

            HWND hBtn = CreateWindowExA(
                0, "BUTTON", "Продолжить",
                WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
                344, 336, 140, 32,
                hwnd, (HMENU)(INT_PTR)ID_BTN_CONTINUE, cs->hInstance, NULL);
            SendMessageA(hBtn, WM_SETFONT, (WPARAM)hFont, TRUE);
            return 0;
        }
        case WM_COMMAND:
        {
            if (LOWORD(wParam) == ID_BTN_CONTINUE && state)
            {
                state->result.enableAutoStart = (SendMessageA(state->hChkStart, BM_GETCHECK, 0, 0) == BST_CHECKED);
                state->result.enableAutoUpdate = (SendMessageA(state->hChkUpdate, BM_GETCHECK, 0, 0) == BST_CHECKED);
                state->result.accepted = true;
                state->done = true;
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }
        case WM_CLOSE:
        {
            if (state)
            {
                state->result.accepted = false;
                state->done = true;
            }
            DestroyWindow(hwnd);
            return 0;
        }
        }
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }

    inline FirstRunResult showFirstRunWindow(const char *disclaimerBody, const char *windowTitle = "Desktop Cats v3.0 - Первый запуск")
    {
        HINSTANCE hInst = GetModuleHandleA(NULL);
        const char *clsName = "DesktopCatsFirstRunClass";

        WNDCLASSA wc = {};
        wc.lpfnWndProc = FirstRunWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorA(NULL, MAKEINTRESOURCEA(32512));
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = clsName;
        RegisterClassA(&wc);

        int winW = 516;
        int winH = 420;
        int posX = (GetSystemMetrics(SM_CXSCREEN) - winW) / 2;
        int posY = (GetSystemMetrics(SM_CYSCREEN) - winH) / 2;

        DialogState state;
        HWND hwnd = CreateWindowExA(
            WS_EX_TOPMOST, clsName, windowTitle,
            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
            posX, posY, winW, winH,
            NULL, NULL, hInst, &state);

        if (!hwnd)
            return state.result;

        SetDlgItemTextA(hwnd, ID_EDIT_DISCLAIMER, disclaimerBody ? disclaimerBody : "");
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);

        MSG msg;
        while (!state.done && GetMessageA(&msg, NULL, 0, 0) > 0)
        {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }

        UnregisterClassA(clsName, hInst);
        return state.result;
    }
}
