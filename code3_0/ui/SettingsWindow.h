#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <string>
#include <vector>
#include <cstdio>

#pragma comment(lib, "comctl32.lib")

struct HotkeyBind
{
    int vk = 0;
    bool ctrl = true;
    bool alt = true;
    bool shift = false;
    bool requireA = true;
};

enum HotkeyAction
{
    HK_STEAL = 0,
    HK_YARN,
    HK_AUTO,
    HK_CLAWS,
    HK_SKIN,
    HK_EFFECT,
    HK_LASER,
    HK_COLLISION,
    HK_CAPTURE,
    HK_HIDE,
    HK_SIT,
    HK_HUD,
    HK_ADD_CAT,
    HK_REM_CAT,
    HK_SCALE_UP,
    HK_SCALE_DOWN,
    HK_MUSIC,
    HK_TRAMPOLINE,
    HK_SOUND,
    HK_EXIT,
    HK_COUNT
};

struct AppSettings
{
    int catCount = 1;
    int scale = 4;
    int catAlpha = 255;
    int skinIndex = 0;
    int effectMode = 0;

    bool stealCursorMode = false;
    bool yarnMode = false;
    bool autonomousLife = false;
    bool allowSurfaceClimb = true;
    bool enableCatCollisions = true;
    bool laserMode = false;

    bool dayNightEnabled = false;
    int dayNightSpeed = 10; // 1..50 (делится на 10.0f)
    bool showCelestials = true;

    int sleepDelaySec = 5; // Задержка до сна (1..60 сек)
    int themeMode = 0;     // 0 = Как в системе, 1 = Светлая, 2 = Тёмная

    bool musicReaction = false;
    bool trampolineMode = false;
    bool catSounds = true;

    bool autoStart = false;
    bool autoUpdate = false;
    bool captureVisible = false;
    bool showHud = true;

    HotkeyBind keys[HK_COUNT];

    void resetDefaultHotkeys()
    {
        int defaultVks[HK_COUNT] = {
            '1', '2', '3', '4', '5', '6', '7', '8', '9',
            'E', 'S', 'H', VK_RIGHT, VK_LEFT, VK_UP, VK_DOWN,
            'M', 'T', 'V', VK_END};
        for (int i = 0; i < HK_COUNT; ++i)
        {
            keys[i] = {defaultVks[i], true, true, false, true};
        }
    }

    AppSettings()
    {
        resetDefaultHotkeys();
    }
};
namespace SettingsUI
{
    inline const char *getActionLabel(int idx)
    {
        static const char *labels[HK_COUNT] = {
            "Кража курсора", "Клубки ниток", "Автономная жизнь", "Лазанье по окнам",
            "Смена скина", "Смена эффекта", "Лазерная указка", "Коллизии котов",
            "Видимость на записи", "Спрятать стаю", "Сидеть на месте", "Подсказки (HUD)",
            "Добавить кота", "Убрать кота", "Увеличить размер", "Уменьшить размер",
            "Реакция на музыку", "Батут на экране", "Звуки котиков", "Выход"};
        return (idx >= 0 && idx < HK_COUNT) ? labels[idx] : "";
    }

    inline std::string formatHotkey(const HotkeyBind &hk)
    {
        if (hk.vk == 0)
            return "Не назначено";
        std::string res;
        if (hk.ctrl)
            res += "Ctrl + ";
        if (hk.alt)
            res += "Alt + ";
        if (hk.shift)
            res += "Shift + ";
        if (hk.requireA)
            res += "A + ";

        if (hk.vk >= '0' && hk.vk <= '9')
            res += (char)hk.vk;
        else if (hk.vk >= 'A' && hk.vk <= 'Z')
            res += (char)hk.vk;
        else if (hk.vk == VK_UP)
            res += "Up";
        else if (hk.vk == VK_DOWN)
            res += "Down";
        else if (hk.vk == VK_LEFT)
            res += "Left";
        else if (hk.vk == VK_RIGHT)
            res += "Right";
        else if (hk.vk == VK_END)
            res += "End";
        else if (hk.vk == VK_HOME)
            res += "Home";
        else if (hk.vk == VK_SPACE)
            res += "Space";
        else if (hk.vk >= VK_F1 && hk.vk <= VK_F12)
            res += "F" + std::to_string(hk.vk - VK_F1 + 1);
        else
        {
            char buf[32];
            UINT scan = MapVirtualKeyA(hk.vk, MAPVK_VK_TO_VSC);
            if (GetKeyNameTextA(scan << 16, buf, sizeof(buf)) > 0)
                res += buf;
            else
                res += "Key(" + std::to_string(hk.vk) + ")";
        }
        return res;
    }

    inline bool isSystemDarkTheme()
    {
        HKEY hKey;
        if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0, KEY_READ, &hKey) != ERROR_SUCCESS)
            return false;
        DWORD val = 1, sz = sizeof(val);
        RegQueryValueExA(hKey, "AppsUseLightTheme", NULL, NULL, (LPBYTE)&val, &sz);
        RegCloseKey(hKey);
        return (val == 0);
    }

    inline void applyWindowTheme(HWND hwnd, bool dark)
    {
        BOOL useDark = dark ? TRUE : FALSE;
        DwmSetWindowAttribute(hwnd, 20, &useDark, sizeof(useDark));
        DwmSetWindowAttribute(hwnd, 19, &useDark, sizeof(useDark));

        HMODULE hUx = LoadLibraryA("uxtheme.dll");
        if (hUx)
        {
            using fnSetWindowTheme = HRESULT(WINAPI *)(HWND, LPCWSTR, LPCWSTR);
            auto pSetWindowTheme = (fnSetWindowTheme)GetProcAddress(hUx, "SetWindowTheme");
            if (pSetWindowTheme)
            {
                struct ThemeParam
                {
                    fnSetWindowTheme fn;
                    LPCWSTR name;
                };
                ThemeParam tp = {pSetWindowTheme, dark ? L"DarkMode_Explorer" : NULL};
                EnumChildWindows(hwnd, [](HWND hChild, LPARAM lParam) -> BOOL
                                 {
                    auto* p = reinterpret_cast<ThemeParam*>(lParam);
                    char cls[64] = {};
                    GetClassNameA(hChild, cls, sizeof(cls));
                    std::string c(cls);
                    if (c == "ComboBox")
                    {
                        p->fn(hChild, p->name, NULL);
                        SendMessageA(hChild, WM_THEMECHANGED, 0, 0);
                    }
                    else if (c == "msctls_trackbar32")
                    {
                        ShowWindow(hChild, SW_HIDE);
                        ShowWindow(hChild, SW_SHOW);
                    }
                    return TRUE; }, reinterpret_cast<LPARAM>(&tp));
            }
            FreeLibrary(hUx);
        }
        RedrawWindow(hwnd, NULL, NULL, RDW_ERASE | RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    }

    struct DialogContext
    {
        AppSettings *cfg = nullptr;
        bool saved = false;
        bool closed = false;
        bool checkUpdateNow = false;
        bool reloadTheme = false;
        bool isDark = false;
        HBRUSH hDarkBgBrush = nullptr;
        int listeningAction = -1;

        HWND hSliderCats = nullptr, hLblCats = nullptr;
        HWND hSliderScale = nullptr, hLblScale = nullptr;
        HWND hSliderAlpha = nullptr, hLblAlpha = nullptr;
        HWND hComboSkin = nullptr, hComboEffect = nullptr;

        HWND hChkSteal = nullptr, hChkYarn = nullptr, hChkAuto = nullptr;
        HWND hChkClaws = nullptr, hChkColl = nullptr, hChkLaser = nullptr;

        HWND hChkDayNight = nullptr, hSliderDaySpeed = nullptr, hLblDaySpeed = nullptr, hChkCelestials = nullptr;
        HWND hSliderSleep = nullptr, hLblSleep = nullptr;
        HWND hComboTheme = nullptr;
        HWND hChkMusic = nullptr, hChkTramp = nullptr, hChkSound = nullptr;
        HWND hChkStart = nullptr, hChkUpdate = nullptr, hChkCapture = nullptr, hChkHud = nullptr;

        HWND hBtnBind[HK_COUNT] = {};
    };

    inline constexpr int ID_SLIDER_CATS = 3001;
    inline constexpr int ID_SLIDER_SCALE = 3002;
    inline constexpr int ID_SLIDER_ALPHA = 3003;
    inline constexpr int ID_SLIDER_DAYSPEED = 3004;
    inline constexpr int ID_BTN_RESET_KEYS = 3010;
    inline constexpr int ID_BTN_SAVE_CLOSE = 3011;
    inline constexpr int ID_BTN_BIND_BASE = 3100;

    inline void updateSliderLabels(DialogContext *ctx)
    {
        char buf[64];
        int cats = (int)SendMessageA(ctx->hSliderCats, TBM_GETPOS, 0, 0);
        sprintf_s(buf, "Котиков: %d", cats);
        SetWindowTextA(ctx->hLblCats, buf);

        int sc = (int)SendMessageA(ctx->hSliderScale, TBM_GETPOS, 0, 0);
        sprintf_s(buf, "Масштаб: %dx", sc);
        SetWindowTextA(ctx->hLblScale, buf);

        int al = (int)SendMessageA(ctx->hSliderAlpha, TBM_GETPOS, 0, 0);
        sprintf_s(buf, "Прозрачность: %d", al);
        SetWindowTextA(ctx->hLblAlpha, buf);

        int spd = (int)SendMessageA(ctx->hSliderDaySpeed, TBM_GETPOS, 0, 0);
        sprintf_s(buf, "Скорость суток: %.1fx", spd / 10.0f);
        SetWindowTextA(ctx->hLblDaySpeed, buf);
    }

    inline void updateCheckLabels(DialogContext *ctx)
    {
        auto syncChk = [](HWND hChk, const char *baseTitle)
        {
            if (!hChk)
                return;
            bool on = (SendMessageA(hChk, BM_GETCHECK, 0, 0) == BST_CHECKED);
            std::string full = std::string(baseTitle) + (on ? " (Вкл)" : " (Выкл)");
            SetWindowTextA(hChk, full.c_str());
        };

        syncChk(ctx->hChkSteal, "Кража курсора");
        syncChk(ctx->hChkYarn, "Клубки ниток");
        syncChk(ctx->hChkAuto, "Автономная жизнь");
        syncChk(ctx->hChkClaws, "Лазанье по окнам");
        syncChk(ctx->hChkColl, "Коллизии котов");
        syncChk(ctx->hChkLaser, "Лазерная указка");
        syncChk(ctx->hChkDayNight, "День и ночь");
        syncChk(ctx->hChkCelestials, "Солнце и луна");
        syncChk(ctx->hChkMusic, "Реакция на музыку");
        syncChk(ctx->hChkTramp, "Батут на экране");
        syncChk(ctx->hChkSound, "Звуки котиков");
        syncChk(ctx->hChkStart, "Автозапуск Windows");
        syncChk(ctx->hChkUpdate, "Автообновление");
        syncChk(ctx->hChkCapture, "Видимость на записи");
        syncChk(ctx->hChkHud, "Подсказки (HUD)");
    }

    inline LRESULT CALLBACK SettingsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        DialogContext *ctx = reinterpret_cast<DialogContext *>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));

        if (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN)
        {
            if (ctx && ctx->listeningAction >= 0 && ctx->listeningAction < HK_COUNT)
            {
                int vk = (int)wParam;
                if (vk != VK_CONTROL && vk != VK_MENU && vk != VK_SHIFT && vk != VK_LWIN && vk != VK_RWIN)
                {
                    if (vk == VK_ESCAPE)
                    {
                        SetWindowTextA(ctx->hBtnBind[ctx->listeningAction], formatHotkey(ctx->cfg->keys[ctx->listeningAction]).c_str());
                        ctx->listeningAction = -1;
                        return 0;
                    }
                    HotkeyBind nb;
                    nb.vk = vk;
                    nb.ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
                    nb.alt = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
                    nb.shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
                    nb.requireA = (vk != 'A') && ((GetAsyncKeyState('A') & 0x8000) != 0);

                    ctx->cfg->keys[ctx->listeningAction] = nb;
                    SetWindowTextA(ctx->hBtnBind[ctx->listeningAction], formatHotkey(nb).c_str());
                    ctx->listeningAction = -1;
                    return 0;
                }
            }
        }

        switch (msg)
        {
        case WM_CREATE:
        {
            CREATESTRUCTA *cs = reinterpret_cast<CREATESTRUCTA *>(lParam);
            ctx = reinterpret_cast<DialogContext *>(cs->lpCreateParams);
            SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(ctx));
            HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);

            auto makeLabel = [&](const char *txt, int x, int y, int w, int h) -> HWND
            {
                HWND hw = CreateWindowExA(0, "STATIC", txt, WS_CHILD | WS_VISIBLE, x, y, w, h, hwnd, NULL, cs->hInstance, NULL);
                SendMessageA(hw, WM_SETFONT, (WPARAM)hFont, TRUE);
                return hw;
            };
            auto makeCheck = [&](const char *txt, int x, int y, int w, bool val) -> HWND
            {
                HWND hw = CreateWindowExA(0, "BUTTON", txt, WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX, x, y, w, 22, hwnd, NULL, cs->hInstance, NULL);
                SendMessageA(hw, WM_SETFONT, (WPARAM)hFont, TRUE);
                SendMessageA(hw, BM_SETCHECK, val ? BST_CHECKED : BST_UNCHECKED, 0);
                return hw;
            };
            auto makeSlider = [&](int id, int x, int y, int w, int minV, int maxV, int curV) -> HWND
            {
                HWND hw = CreateWindowExA(0, TRACKBAR_CLASSA, "", WS_CHILD | WS_VISIBLE | TBS_HORZ | TBS_NOTICKS | TBS_TRANSPARENTBKGND, x, y, w, 24, hwnd, (HMENU)(INT_PTR)id, cs->hInstance, NULL);
                SendMessageA(hw, TBM_SETRANGE, TRUE, MAKELPARAM(minV, maxV));
                SendMessageA(hw, TBM_SETPOS, TRUE, curV);
                return hw;
            };

            // --- Левая колонка: Основные параметры ---
            ctx->hLblCats = makeLabel("Котиков: 1", 16, 14, 165, 18);
            ctx->hSliderCats = makeSlider(ID_SLIDER_CATS, 190, 12, 180, 0, 50, ctx->cfg->catCount);

            ctx->hLblScale = makeLabel("Масштаб: 4x", 16, 44, 165, 18);
            ctx->hSliderScale = makeSlider(ID_SLIDER_SCALE, 190, 42, 180, 2, 10, ctx->cfg->scale);

            ctx->hLblAlpha = makeLabel("Прозрачность: 255", 16, 74, 165, 18);
            ctx->hSliderAlpha = makeSlider(ID_SLIDER_ALPHA, 190, 72, 180, 25, 255, ctx->cfg->catAlpha);

            makeLabel("Скин котиков:", 16, 108, 165, 20);
            ctx->hComboSkin = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 190, 105, 180, 220, hwnd, NULL, cs->hInstance, NULL);
            SendMessageA(ctx->hComboSkin, WM_SETFONT, (WPARAM)hFont, TRUE);

            makeLabel("Погодный эффект:", 16, 138, 165, 20);
            ctx->hComboEffect = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST, 190, 135, 180, 140, hwnd, NULL, cs->hInstance, NULL);
            SendMessageA(ctx->hComboEffect, WM_SETFONT, (WPARAM)hFont, TRUE);
            const char *effNames[4] = {"Выключено", "Лёгкий снег", "Вечеринка", "Глубокие сугробы"};
            for (int i = 0; i < 4; ++i)
                SendMessageA(ctx->hComboEffect, CB_ADDSTRING, 0, (LPARAM)effNames[i]);
            SendMessageA(ctx->hComboEffect, CB_SETCURSEL, ctx->cfg->effectMode, 0);

            // Режимы поведения
            ctx->hChkSteal = makeCheck("Кража курсора", 16, 172, 180, ctx->cfg->stealCursorMode);
            ctx->hChkYarn = makeCheck("Клубки ниток", 205, 172, 170, ctx->cfg->yarnMode);
            ctx->hChkAuto = makeCheck("Автономная жизнь", 16, 198, 180, ctx->cfg->autonomousLife);
            ctx->hChkClaws = makeCheck("Лазанье по окнам", 205, 198, 170, ctx->cfg->allowSurfaceClimb);
            ctx->hChkColl = makeCheck("Коллизии между котами", 16, 224, 185, ctx->cfg->enableCatCollisions);
            ctx->hChkLaser = makeCheck("Лазерная указка", 205, 224, 170, ctx->cfg->laserMode);

            // День и ночь
            ctx->hChkDayNight = makeCheck("Цикл дня и ночи", 16, 260, 180, ctx->cfg->dayNightEnabled);
            ctx->hChkCelestials = makeCheck("Солнце и луна", 205, 260, 170, ctx->cfg->showCelestials);
            ctx->hLblDaySpeed = makeLabel("Скорость суток: 1.0x", 16, 290, 165, 18);
            ctx->hSliderDaySpeed = makeSlider(ID_SLIDER_DAYSPEED, 190, 288, 180, 1, 50, ctx->cfg->dayNightSpeed);

            // Время до сна
            ctx->hLblSleep = makeLabel(("Сон через: " + std::to_string(ctx->cfg->sleepDelaySec) + " сек").c_str(), 16, 320, 165, 18);
            ctx->hSliderSleep = makeSlider(0, 190, 318, 180, 1, 60, ctx->cfg->sleepDelaySec);

            // Выбор темы оформления
            makeLabel("Тема интерфейса:", 16, 352, 165, 20);
            ctx->hComboTheme = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST, 190, 349, 180, 120, hwnd, (HMENU)4010, cs->hInstance, NULL);
            SendMessageA(ctx->hComboTheme, WM_SETFONT, (WPARAM)hFont, TRUE);
            const char *themeNames[3] = {"Как в системе", "Светлая", "Тёмная"};
            for (int i = 0; i < 3; ++i)
                SendMessageA(ctx->hComboTheme, CB_ADDSTRING, 0, (LPARAM)themeNames[i]);
            SendMessageA(ctx->hComboTheme, CB_SETCURSEL, ctx->cfg->themeMode, 0);

            // Новые интерактивные режимы
            ctx->hChkMusic = makeCheck("Реакция на музыку", 16, 384, 180, ctx->cfg->musicReaction);
            ctx->hChkTramp = makeCheck("Батут на экране", 205, 384, 170, ctx->cfg->trampolineMode);
            ctx->hChkSound = makeCheck("Звуки котиков", 16, 410, 180, ctx->cfg->catSounds);

            // Системные настройки
            ctx->hChkStart = makeCheck("Автозапуск Windows", 16, 444, 180, ctx->cfg->autoStart);
            ctx->hChkUpdate = makeCheck("Автообновление", 205, 444, 170, ctx->cfg->autoUpdate);
            ctx->hChkCapture = makeCheck("Видимость на записи", 16, 470, 180, ctx->cfg->captureVisible);
            ctx->hChkHud = makeCheck("Подсказки (HUD)", 205, 470, 170, ctx->cfg->showHud);

            HWND hCheckUpd = CreateWindowExA(0, "BUTTON", "Проверить обновления", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 16, 506, 180, 28, hwnd, (HMENU)4011, cs->hInstance, NULL);
            SendMessageA(hCheckUpd, WM_SETFONT, (WPARAM)hFont, TRUE);

            ctx->hDarkBgBrush = CreateSolidBrush(RGB(32, 32, 32));
            ctx->isDark = (ctx->cfg->themeMode == 2) || (ctx->cfg->themeMode == 0 && isSystemDarkTheme());
            applyWindowTheme(hwnd, ctx->isDark);

            // --- Правая колонка: Горячие клавиши ---
            makeLabel("Горячие клавиши (нажмите кнопку для смены):", 395, 14, 345, 18);
            for (int i = 0; i < HK_COUNT; ++i)
            {
                int rowY = 38 + i * 24;
                makeLabel(getActionLabel(i), 395, rowY + 3, 175, 18);
                ctx->hBtnBind[i] = CreateWindowExA(
                    0, "BUTTON", formatHotkey(ctx->cfg->keys[i]).c_str(),
                    WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                    575, rowY, 165, 22,
                    hwnd, (HMENU)(INT_PTR)(ID_BTN_BIND_BASE + i), cs->hInstance, NULL);
                SendMessageA(ctx->hBtnBind[i], WM_SETFONT, (WPARAM)hFont, TRUE);
            }

            HWND hReset = CreateWindowExA(0, "BUTTON", "Сбросить клавиши по умолчанию", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 395, 530, 210, 32, hwnd, (HMENU)(INT_PTR)ID_BTN_RESET_KEYS, cs->hInstance, NULL);
            SendMessageA(hReset, WM_SETFONT, (WPARAM)hFont, TRUE);

            HWND hSave = CreateWindowExA(0, "BUTTON", "Сохранить и закрыть", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 615, 530, 125, 32, hwnd, (HMENU)(INT_PTR)ID_BTN_SAVE_CLOSE, cs->hInstance, NULL);
            SendMessageA(hSave, WM_SETFONT, (WPARAM)hFont, TRUE);

            updateSliderLabels(ctx);
            updateCheckLabels(ctx);
            return 0;
        }
        case WM_ERASEBKGND:
        {
            if (ctx && ctx->isDark && ctx->hDarkBgBrush)
            {
                RECT rc;
                GetClientRect(hwnd, &rc);
                FillRect((HDC)wParam, &rc, ctx->hDarkBgBrush);
                return 1;
            }
            break;
        }

        case WM_CTLCOLORDLG:
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN:
        {
            HDC hdc = (HDC)wParam;
            if (ctx && ctx->isDark && ctx->hDarkBgBrush)
            {
                SetTextColor(hdc, RGB(240, 240, 240));
                SetBkColor(hdc, RGB(32, 32, 32));
                return (INT_PTR)ctx->hDarkBgBrush;
            }
            else
            {
                SetTextColor(hdc, GetSysColor(COLOR_WINDOWTEXT));
                SetBkColor(hdc, GetSysColor(COLOR_BTNFACE));
                return (INT_PTR)GetSysColorBrush(COLOR_BTNFACE);
            }
        }

        case WM_HSCROLL:
        {
            if (ctx)
                updateSliderLabels(ctx);

            if ((HWND)lParam == ctx->hSliderSleep)
            {
                int v = (int)SendMessageA(ctx->hSliderSleep, TBM_GETPOS, 0, 0);
                SetWindowTextA(ctx->hLblSleep, ("Сон через: " + std::to_string(v) + " сек").c_str());
            }

            return 0;
        }
        case WM_COMMAND:
        {
            if (!ctx)
                break;
            int id = LOWORD(wParam);
            if (HIWORD(wParam) == BN_CLICKED)
                updateCheckLabels(ctx);
            if (id >= ID_BTN_BIND_BASE && id < ID_BTN_BIND_BASE + HK_COUNT)
            {
                int idx = id - ID_BTN_BIND_BASE;
                if (ctx->listeningAction >= 0)
                    SetWindowTextA(ctx->hBtnBind[ctx->listeningAction], formatHotkey(ctx->cfg->keys[ctx->listeningAction]).c_str());
                ctx->listeningAction = idx;
                SetWindowTextA(ctx->hBtnBind[idx], "[ Нажмите сочетание... ]");
                SetFocus(hwnd);
                return 0;
            }
            if (id == 4010 && HIWORD(wParam) == CBN_SELCHANGE)
            {
                int sel = (int)SendMessageA(ctx->hComboTheme, CB_GETCURSEL, 0, 0);
                ctx->cfg->themeMode = sel;
                ctx->isDark = (sel == 2) || (sel == 0 && isSystemDarkTheme());
                applyWindowTheme(hwnd, ctx->isDark);

                HINSTANCE hInst = (HINSTANCE)GetWindowLongPtrA(hwnd, GWLP_HINSTANCE);
                auto recreateSlider = [&](HWND &hSl, int slId, int x, int y, int w, int minV, int maxV)
                {
                    int cur = (int)SendMessageA(hSl, TBM_GETPOS, 0, 0);
                    DestroyWindow(hSl);
                    hSl = CreateWindowExA(0, TRACKBAR_CLASSA, "", WS_CHILD | WS_VISIBLE | TBS_HORZ | TBS_NOTICKS | TBS_TRANSPARENTBKGND, x, y, w, 24, hwnd, (HMENU)(INT_PTR)slId, hInst, NULL);
                    SendMessageA(hSl, TBM_SETRANGE, TRUE, MAKELPARAM(minV, maxV));
                    SendMessageA(hSl, TBM_SETPOS, TRUE, cur);
                };

                recreateSlider(ctx->hSliderCats, ID_SLIDER_CATS, 190, 12, 180, 0, 50);
                recreateSlider(ctx->hSliderScale, ID_SLIDER_SCALE, 190, 42, 180, 2, 10);
                recreateSlider(ctx->hSliderAlpha, ID_SLIDER_ALPHA, 190, 72, 180, 25, 255);
                recreateSlider(ctx->hSliderDaySpeed, ID_SLIDER_DAYSPEED, 190, 288, 180, 1, 50);
                recreateSlider(ctx->hSliderSleep, 0, 190, 318, 180, 1, 60);
                return 0;
            }

            if (id == 4011)
            {
                ctx->checkUpdateNow = true;
                ctx->closed = true;
                DestroyWindow(hwnd);
                return 0;
            }
            if (id == ID_BTN_RESET_KEYS)
            {
                ctx->cfg->resetDefaultHotkeys();
                ctx->listeningAction = -1;
                for (int i = 0; i < HK_COUNT; ++i)
                    SetWindowTextA(ctx->hBtnBind[i], formatHotkey(ctx->cfg->keys[i]).c_str());
                return 0;
            }
            if (id == ID_BTN_SAVE_CLOSE)
            {
                ctx->cfg->catCount = (int)SendMessageA(ctx->hSliderCats, TBM_GETPOS, 0, 0);
                ctx->cfg->scale = (int)SendMessageA(ctx->hSliderScale, TBM_GETPOS, 0, 0);
                ctx->cfg->catAlpha = (int)SendMessageA(ctx->hSliderAlpha, TBM_GETPOS, 0, 0);
                ctx->cfg->skinIndex = (int)SendMessageA(ctx->hComboSkin, CB_GETCURSEL, 0, 0);
                ctx->cfg->effectMode = (int)SendMessageA(ctx->hComboEffect, CB_GETCURSEL, 0, 0);
                ctx->cfg->stealCursorMode = (SendMessageA(ctx->hChkSteal, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->yarnMode = (SendMessageA(ctx->hChkYarn, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->autonomousLife = (SendMessageA(ctx->hChkAuto, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->allowSurfaceClimb = (SendMessageA(ctx->hChkClaws, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->enableCatCollisions = (SendMessageA(ctx->hChkColl, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->laserMode = (SendMessageA(ctx->hChkLaser, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->dayNightEnabled = (SendMessageA(ctx->hChkDayNight, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->showCelestials = (SendMessageA(ctx->hChkCelestials, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->dayNightSpeed = (int)SendMessageA(ctx->hSliderDaySpeed, TBM_GETPOS, 0, 0);
                ctx->cfg->sleepDelaySec = (int)SendMessageA(ctx->hSliderSleep, TBM_GETPOS, 0, 0);
                ctx->cfg->musicReaction = (SendMessageA(ctx->hChkMusic, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->trampolineMode = (SendMessageA(ctx->hChkTramp, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->catSounds = (SendMessageA(ctx->hChkSound, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->autoStart = (SendMessageA(ctx->hChkStart, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->autoUpdate = (SendMessageA(ctx->hChkUpdate, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->captureVisible = (SendMessageA(ctx->hChkCapture, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->showHud = (SendMessageA(ctx->hChkHud, BM_GETCHECK, 0, 0) == BST_CHECKED);
                ctx->cfg->themeMode = (int)SendMessageA(ctx->hComboTheme, CB_GETCURSEL, 0, 0);
                ctx->saved = true;
                ctx->closed = true;
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }
        case WM_CLOSE:
        {
            if (ctx)
            {
                if (ctx->hDarkBgBrush)
                {
                    DeleteObject(ctx->hDarkBgBrush);
                    ctx->hDarkBgBrush = nullptr;
                }
                ctx->closed = true;
            }
            DestroyWindow(hwnd);
            return 0;
        }
        }
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }

    inline bool showSettingsWindow(AppSettings &cfg, const std::vector<std::string> &skinNames, bool *outCheckUpdate = nullptr)
    {
        INITCOMMONCONTROLSEX icex = {sizeof(INITCOMMONCONTROLSEX), ICC_BAR_CLASSES};
        InitCommonControlsEx(&icex);

        HINSTANCE hInst = GetModuleHandleA(NULL);
        const char *clsName = "DesktopCatsSettingsClass";

        WNDCLASSA wc = {};
        wc.lpfnWndProc = SettingsWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorA(NULL, MAKEINTRESOURCEA(32512));
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = clsName;
        RegisterClassA(&wc);

        int winW = 760;
        int winH = 650;
        int posX = (GetSystemMetrics(SM_CXSCREEN) - winW) / 2;
        int posY = (GetSystemMetrics(SM_CYSCREEN) - winH) / 2;

        DialogContext ctx;
        ctx.cfg = &cfg;

        HWND hwnd = CreateWindowExA(
            WS_EX_TOPMOST, clsName, "Desktop Cats v3.0 - Настройки",
            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
            posX, posY, winW, winH,
            NULL, NULL, hInst, &ctx);

        if (!hwnd)
            return false;

        for (const auto &s : skinNames)
            SendMessageA(ctx.hComboSkin, CB_ADDSTRING, 0, (LPARAM)s.c_str());
        SendMessageA(ctx.hComboSkin, CB_SETCURSEL, cfg.skinIndex, 0);

        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);

        MSG msg;
        while (!ctx.closed && GetMessageA(&msg, NULL, 0, 0) > 0)
        {
            if (ctx.listeningAction != -1 && (msg.message == WM_KEYDOWN || msg.message == WM_SYSKEYDOWN))
            {
                int vk = (int)msg.wParam;
                if (vk != VK_CONTROL && vk != VK_MENU && vk != VK_SHIFT && vk != VK_LWIN && vk != VK_RWIN)
                {
                    if (vk == VK_ESCAPE)
                    {
                        SetWindowTextA(ctx.hBtnBind[ctx.listeningAction], formatHotkey(cfg.keys[ctx.listeningAction]).c_str());
                        ctx.listeningAction = -1;
                        continue;
                    }

                    bool ctrlDown = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
                    bool altDown = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;

                    if (vk == 'A' && ctrlDown && altDown)
                    {
                        SetWindowTextA(ctx.hBtnBind[ctx.listeningAction], "Ctrl + Alt + A + ...");
                        continue;
                    }

                    HotkeyBind nb;
                    nb.vk = vk;
                    nb.ctrl = ctrlDown;
                    nb.alt = altDown;
                    nb.shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
                    nb.requireA = ((GetAsyncKeyState('A') & 0x8000) != 0 && vk != 'A');

                    cfg.keys[ctx.listeningAction] = nb;
                    SetWindowTextA(ctx.hBtnBind[ctx.listeningAction], formatHotkey(nb).c_str());
                    ctx.listeningAction = -1;
                    continue;
                }
            }

            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }

        if (ctx.hDarkBgBrush)
            DeleteObject(ctx.hDarkBgBrush);

        UnregisterClassA(clsName, hInst);
        if (outCheckUpdate)
            *outCheckUpdate = ctx.checkUpdateNow;
        return ctx.saved;
    }
}
