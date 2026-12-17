#include "GhostOverlay.h"
#include "CatSkins.h"
#include "AutoUpdater.h"
#include "ScreenEffects.h"
#include <dwmapi.h>
#include <shellapi.h>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <random>

#define WM_TRAYICON (WM_USER + 1)
#define ID_TRAY_ADD_CAT 1001
#define ID_TRAY_REM_CAT 1002
#define ID_TRAY_YARN 1003
#define ID_TRAY_AUTO_LIFE 1004
#define ID_TRAY_STEAL 1005
#define ID_TRAY_SURFACE 1006
#define ID_TRAY_SKIN 1007
#define ID_TRAY_HIDE_CATS 1008
#define ID_TRAY_TOGGLE_HUD 1009
#define ID_TRAY_AUTOSTART 1010
#define ID_TRAY_UPDATE 1011
#define ID_TRAY_EXIT 1012
#define ID_TRAY_EFFECT 1013

struct WindowBox
{
    HWND hwnd;
    int left, right, top, bottom;
    bool isFloor;
};

using BoxList = std::vector<WindowBox>;

struct Cat
{
    float x = 0.0f, y = 0.0f;
    float velX = 0.0f, velY = 0.0f;
    bool onGround = false;
    bool isClimbing = false;
    bool isSurfaceClimbing = false;
    bool facingRight = true;
    int climbCooldown = 0;
    int jumpCooldown = 0;
    int ledgeVaultFrames = 0;
    int loveTimer = 0;
    int animOffset = 0;
    int chosenWallSide = 0;
    HWND targetRoofHwnd = nullptr;
    bool isSleeping = false;
    float autoTargetX = 300.0f;
    int autoDecisionTimer = 0;
    CatPalette palette;
    WindowBox currentPlatform = {nullptr, -500, 5000, 1000, 1500, true};
};

using CatList = std::vector<Cat>;

struct Yarn
{
    float x = 0.0f, y = 0.0f;
    float velX = 0.0f, velY = 0.0f;
    int size = 32;
};

using YarnList = std::vector<Yarn>;

struct AppConfig
{
    int catCount = 1;
    int scale = 4;
    int catAlpha = 255;
    bool showHud = true;
    bool allowSurfaceClimb = true;
    int skinIndex = 0;
};

void saveConfig(const AppConfig &cfg)
{
    std::ofstream out("config.txt");
    if (out.is_open())
    {
        out << cfg.catCount << "\n"
            << cfg.scale << "\n"
            << cfg.catAlpha << "\n"
            << (cfg.showHud ? 1 : 0) << "\n"
            << (cfg.allowSurfaceClimb ? 1 : 0) << "\n"
            << cfg.skinIndex << "\n";
    }
}

AppConfig loadConfig()
{
    AppConfig cfg;
    std::ifstream in("config.txt");
    if (in.is_open())
    {
        int hudFlag = 1, surfFlag = 1;
        if (in >> cfg.catCount >> cfg.scale >> cfg.catAlpha >> hudFlag)
        {
            in >> surfFlag >> cfg.skinIndex;
            cfg.catCount = std::max(0, std::min(50, cfg.catCount));
            cfg.scale = std::max(2, std::min(10, cfg.scale));
            cfg.catAlpha = std::max(25, std::min(255, cfg.catAlpha));
            cfg.showHud = (hudFlag != 0);
            cfg.allowSurfaceClimb = (surfFlag != 0);
            cfg.skinIndex = std::max(0, std::min(getSkinCount() - 1, cfg.skinIndex));
        }
    }
    return cfg;
}

bool isWindowPhysicallyAt(HWND targetHwnd, int px, int py)
{
    if (!targetHwnd || !IsWindow(targetHwnd) || !IsWindowVisible(targetHwnd) || IsIconic(targetHwnd))
        return false;
    POINT pt = {px, py};
    HWND hitHwnd = WindowFromPoint(pt);
    if (!hitHwnd)
        return false;
    return GetAncestor(hitHwnd, GA_ROOT) == targetHwnd;
}

BoxList getWindowBoxes(int screenW, int screenH)
{
    BoxList boxes;
    EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL
                {
        if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || GetWindowTextLengthA(hwnd) == 0) return TRUE;
        WINDOWPLACEMENT wp = { sizeof(WINDOWPLACEMENT) };
        if (GetWindowPlacement(hwnd, &wp) && wp.showCmd == SW_SHOWMINIMIZED) return TRUE;
        LONG exStyle = GetWindowLongA(hwnd, GWL_EXSTYLE);
        if ((exStyle & WS_EX_TOOLWINDOW) || (exStyle & WS_EX_NOACTIVATE) || (exStyle & WS_EX_TRANSPARENT)) return TRUE;
        char className[256];
        GetClassNameA(hwnd, className, sizeof(className));
        std::string cls(className);
        if (cls == "GhostOverlayMasterClass" || cls == "Progman" || cls == "WorkerW" ||
            cls == "Shell_TrayWnd" || cls == "Windows.UI.Core.CoreWindow") return TRUE;
        int cloaked = 0;
        DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        if (cloaked != 0) return TRUE;
        RECT rect;
        if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rect, sizeof(rect)))) GetWindowRect(hwnd, &rect);
        if (rect.left < -10000 || rect.top < -10000) return TRUE;
        int floorY = GetSystemMetrics(SM_CYSCREEN) - 48;
        int clampedBottom = std::min((int)rect.bottom, floorY);
        if (rect.right - rect.left > 80 && clampedBottom - rect.top > 35 && rect.top > 15) {
            reinterpret_cast<BoxList*>(lParam)->push_back({ hwnd, rect.left, rect.right, rect.top, clampedBottom, false });
        }
        return TRUE; }, reinterpret_cast<LPARAM>(&boxes));
    boxes.push_back({nullptr, -500, screenW + 500, screenH - 48, screenH + 500, true});
    return boxes;
}

int g_trayCommand = 0;

LRESULT CALLBACK TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_TRAYICON && (lParam == WM_RBUTTONUP || lParam == WM_LBUTTONUP))
    {
        POINT pt;
        GetCursorPos(&pt);
        HMENU hMenu = CreatePopupMenu();
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_ADD_CAT, "Add Cat (+)");
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_REM_CAT, "Remove Cat (-)");
        AppendMenuA(hMenu, MF_SEPARATOR, 0, NULL);
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_STEAL, "Toggle Steal Cursor (1)");
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_YARN, "Toggle Yarn Balls (2)");
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_AUTO_LIFE, "Toggle Autonomous Life (3)");
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_SURFACE, "Toggle Surface Climb (4)");
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_SKIN, "Switch Skin (5)");
        AppendMenuA(hMenu, MF_SEPARATOR, 0, NULL);
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_HIDE_CATS, "Hide / Show Cats (E)");
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_TOGGLE_HUD, "Show / Hide Hints (H)");
        AppendMenuA(hMenu, MF_SEPARATOR, 0, NULL);
        AppendMenuA(hMenu, AppSystem::isAutoStartEnabled() ? (MF_STRING | MF_CHECKED) : MF_STRING, ID_TRAY_AUTOSTART, "Run with Windows");
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_UPDATE, "Check for Updates");
        AppendMenuA(hMenu, MF_STRING, ID_TRAY_EXIT, "Exit (End)");
        SetForegroundWindow(hwnd);
        int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_NONOTIFY, pt.x, pt.y, 0, hwnd, NULL);
        DestroyMenu(hMenu);
        if (cmd != 0)
            g_trayCommand = cmd;
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}
int main()
{
    SetProcessDPIAware();

    // Защита от запуска нескольких копий в трее
    HANDLE hSingleMutex = CreateMutexA(NULL, TRUE, "DesktopCatsSingleInstanceMutex");
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        // Даём 1.5 секунды на случай, если старая копия прямо сейчас закрывается при обновлении
        Sleep(1500);
        ReleaseMutex(hSingleMutex);
        CloseHandle(hSingleMutex);
        hSingleMutex = CreateMutexA(NULL, TRUE, "DesktopCatsSingleInstanceMutex");
        if (GetLastError() == ERROR_ALREADY_EXISTS)
        {
            return 0;
        }
    }

    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    std::string dir(exePath);
    SetCurrentDirectoryA(dir.substr(0, dir.find_last_of("\\/")).c_str());

    if (!AppSystem::isAutoStartEnabled())
        AppSystem::setAutoStart(true);
    if (AppSystem::checkAndInstallUpdate(true))
        return 0;

    GhostOverlay screen;

    WNDCLASSA trayWc = {};
    trayWc.lpfnWndProc = TrayWndProc;
    trayWc.hInstance = GetModuleHandleA(NULL);
    trayWc.lpszClassName = "DesktopCatsTrayClass";
    RegisterClassA(&trayWc);
    HWND trayHwnd = CreateWindowA("DesktopCatsTrayClass", "DesktopCatsTray", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, trayWc.hInstance, NULL);

    NOTIFYICONDATAA nid = {sizeof(NOTIFYICONDATAA), trayHwnd, 1, NIF_ICON | NIF_MESSAGE | NIF_TIP, WM_TRAYICON, LoadIconA(NULL, MAKEINTRESOURCEA(32512))};
    strcpy_s(nid.szTip, ("Desktop Cats v" + CURRENT_VERSION).c_str());
    Shell_NotifyIconA(NIM_ADD, &nid);

    std::random_device rd;
    std::mt19937 rng(rd() ^ GetTickCount());

    AppConfig cfg = loadConfig();
    int scale = cfg.scale, catSize = 16 * scale, catAlpha = cfg.catAlpha, currentSkinIdx = cfg.skinIndex;
    bool showHud = cfg.showHud, allowSurfaceClimb = cfg.allowSurfaceClimb;
    int floorY = screen.getHeight() - 48;

    CatList cats;
    for (int i = 0; i < cfg.catCount; ++i)
    {
        Cat c;
        c.x = (screen.getWidth() / 2.0f) + (i - cfg.catCount / 2.0f) * 10.0f;
        c.y = 100.0f;
        c.animOffset = i * 17;
        c.palette = getRandomNaturalPalette(rng);
        c.currentPlatform = {nullptr, -500, screen.getWidth() + 500, floorY, screen.getHeight() + 500, true};
        c.autoTargetX = c.x;
        cats.push_back(c);
    }

    int animTimer = 0, thiefCatIdx = -1, playDir = 1, playTimer = 0, draggedCatIdx = -1, mouseIdleFrames = 0, alphaHoldTimer = 0;
    bool followMouse = true, autonomousLife = false, isHidden = false, stealCursorMode = false, yarnMode = false, currentClickThrough = true, screenClearedWhileHidden = false;
    bool hideComboTrig = false, scaleUpTrig = false, scaleDownTrig = false, addCatTrig = false, remCatTrig = false;
    bool sitTrig = false, hudToggleTrig = false, stealTrig = false, yarnTrig = false, autoLifeTrig = false, surfaceTrig = false, skinTrig = false;
    float dragOffsetX = 0.0f, dragOffsetY = 0.0f;
    POINT lastSetMousePos = {-1, -1}, dragStartMouse = {0, 0}, prevMouse = screen.getMousePos();
    YarnList yarns;

    ScreenEffects effects;
    bool effectTrig = false;

    auto cycleEffect = [&]()
    {
        EffectMode nextMode = EffectMode::None;
        if (effects.getMode() == EffectMode::None)
        {
            nextMode = EffectMode::Snow;
            currentSkinIdx = 8; // Скин Winter (шапочка и шарфик) по умолчанию для снега
        }
        else if (effects.getMode() == EffectMode::Snow)
        {
            nextMode = EffectMode::Party;
            currentSkinIdx = 9; // Скин Party (праздничный колпак) по умолчанию для вечеринки
        }
        else
        {
            nextMode = EffectMode::None;
            currentSkinIdx = 0; // Возвращаем Classic при выключении эффекта
        }
        effects.setMode(nextMode, screen.getWidth(), rng);
        cfg.skinIndex = currentSkinIdx;
        saveConfig(cfg);
    };

    auto spawnYarnForIndex = [&](size_t idx) -> Yarn
    {
        Yarn y;
        y.size = std::max(24, scale * 7);
        y.x = std::max(40.0f, std::min((float)(screen.getWidth() - y.size - 40), cats[idx].x + (rng() % 120 - 60)));
        y.y = 30.0f + (idx % 3) * 25.0f;
        y.velX = (rng() % 2 == 0 ? 1.0f : -1.0f) * (4.0f + (rng() % 5));
        y.velY = 0.0f;
        return y;
    };

    auto addOneCat = [&]()
    {
        if (cats.size() >= 50)
            return;
        Cat newCat;
        float baseX = cats.empty() ? (screen.getWidth() / 2.0f) : (cats.back().x - 20.0f);
        newCat.x = std::max(30.0f, std::min((float)(screen.getWidth() - catSize - 30), baseX));
        newCat.y = 60.0f;
        newCat.animOffset = (int)(cats.size() * 17);
        newCat.palette = getRandomNaturalPalette(rng);
        newCat.currentPlatform = {nullptr, -500, screen.getWidth() + 500, floorY, screen.getHeight() + 500, true};
        newCat.autoTargetX = (float)(100 + rng() % (screen.getWidth() - 200));
        cats.push_back(newCat);
        if (yarnMode)
            yarns.push_back(spawnYarnForIndex(cats.size() - 1));
        cfg.catCount = (int)cats.size();
        saveConfig(cfg);
    };

    auto removeOneCat = [&]()
    {
        if (cats.empty())
            return;
        cats.pop_back();
        if (!yarns.empty())
            yarns.pop_back();
        if (thiefCatIdx >= (int)cats.size())
            thiefCatIdx = -1;
        if (draggedCatIdx >= (int)cats.size())
            draggedCatIdx = -1;
        cfg.catCount = (int)cats.size();
        saveConfig(cfg);
    };

    auto toggleYarn = [&]()
    {
        yarnMode = !yarnMode;
        yarns.clear();
        if (yarnMode)
        {
            followMouse = true;
            for (size_t i = 0; i < cats.size(); ++i)
            {
                cats[i].isSleeping = false;
                yarns.push_back(spawnYarnForIndex(i));
            }
        }
    };

    auto toggleHideCats = [&]()
    {
        isHidden = !isHidden;
        thiefCatIdx = -1;
        draggedCatIdx = -1;
        if (!isHidden)
        {
            screenClearedWhileHidden = false;
            int q = 0;
            for (size_t i = 0; i < cats.size(); ++i)
            {
                cats[i].isClimbing = cats[i].isSurfaceClimbing = cats[i].isSleeping = false;
                cats[i].ledgeVaultFrames = 0;
                cats[i].velY = 0.0f;
                if (cats[i].x >= screen.getWidth() - catSize)
                {
                    cats[i].x = (float)(screen.getWidth() + 10 + q * (catSize + 10));
                    cats[i].y = (float)(floorY - catSize);
                    cats[i].onGround = true;
                    cats[i].currentPlatform = {nullptr, -500, screen.getWidth() + 500, floorY, screen.getHeight() + 500, true};
                    q++;
                }
            }
        }
    };

    while (screen.update(60))
    {
        if (g_trayCommand != 0)
        {
            int cmd = g_trayCommand;
            g_trayCommand = 0;
            if (cmd == ID_TRAY_EXIT)
                break;
            else if (cmd == ID_TRAY_ADD_CAT)
                addOneCat();
            else if (cmd == ID_TRAY_REM_CAT)
                removeOneCat();
            else if (cmd == ID_TRAY_YARN)
                toggleYarn();
            else if (cmd == ID_TRAY_AUTO_LIFE)
            {
                autonomousLife = !autonomousLife;
                if (autonomousLife)
                {
                    stealCursorMode = false;
                    followMouse = true;
                }
            }
            else if (cmd == ID_TRAY_STEAL)
            {
                stealCursorMode = !stealCursorMode;
                thiefCatIdx = -1;
                if (stealCursorMode)
                {
                    autonomousLife = false;
                    followMouse = true;
                }
            }
            else if (cmd == ID_TRAY_SURFACE)
            {
                allowSurfaceClimb = !allowSurfaceClimb;
                cfg.allowSurfaceClimb = allowSurfaceClimb;
                saveConfig(cfg);
            }
            else if (cmd == ID_TRAY_SKIN)
            {
                currentSkinIdx = (currentSkinIdx + 1) % getSkinCount();
                cfg.skinIndex = currentSkinIdx;
                saveConfig(cfg);
            }
            else if (cmd == ID_TRAY_HIDE_CATS)
                toggleHideCats();
            else if (cmd == ID_TRAY_TOGGLE_HUD)
            {
                showHud = !showHud;
                cfg.showHud = showHud;
                saveConfig(cfg);
            }
            else if (cmd == ID_TRAY_AUTOSTART)
                AppSystem::setAutoStart(!AppSystem::isAutoStartEnabled());
            else if (cmd == ID_TRAY_UPDATE)
            {
                if (AppSystem::checkAndInstallUpdate(false))
                    break;
            }
            else if (cmd == ID_TRAY_EFFECT)
                cycleEffect();
        }

        bool ctrlAltA = screen.isKeyDown(VK_CONTROL) && screen.isKeyDown(VK_MENU) && screen.isKeyDown('A');
        if (ctrlAltA && screen.isKeyDown(VK_END))
            break;

        bool hideNow = ctrlAltA && screen.isKeyDown('E');
        if (hideNow && !hideComboTrig)
        {
            toggleHideCats();
            hideComboTrig = true;
        }
        if (!hideNow)
            hideComboTrig = false;

        bool hudNow = ctrlAltA && screen.isKeyDown('H');
        if (hudNow && !hudToggleTrig)
        {
            showHud = !showHud;
            cfg.showHud = showHud;
            saveConfig(cfg);
            hudToggleTrig = true;
        }
        if (!hudNow)
            hudToggleTrig = false;

        bool stealNow = ctrlAltA && (screen.isKeyDown('1') || screen.isKeyDown(VK_NUMPAD1));
        if (stealNow && !stealTrig && !isHidden)
        {
            stealCursorMode = !stealCursorMode;
            thiefCatIdx = -1;
            if (stealCursorMode)
            {
                autonomousLife = false;
                followMouse = true;
            }
            stealTrig = true;
        }
        if (!stealNow)
            stealTrig = false;

        bool yarnNow = ctrlAltA && (screen.isKeyDown('2') || screen.isKeyDown(VK_NUMPAD2));
        if (yarnNow && !yarnTrig && !isHidden)
        {
            toggleYarn();
            yarnTrig = true;
        }
        if (!yarnNow)
            yarnTrig = false;

        bool autoNow = ctrlAltA && (screen.isKeyDown('3') || screen.isKeyDown(VK_NUMPAD3));
        if (autoNow && !autoLifeTrig && !isHidden)
        {
            autonomousLife = !autonomousLife;
            if (autonomousLife)
            {
                stealCursorMode = false;
                followMouse = true;
                for (auto &c : cats)
                {
                    c.isSleeping = false;
                    c.autoDecisionTimer = 0;
                }
            }
            autoLifeTrig = true;
        }
        if (!autoNow)
            autoLifeTrig = false;

        bool surfNow = ctrlAltA && (screen.isKeyDown('4') || screen.isKeyDown(VK_NUMPAD4));
        if (surfNow && !surfaceTrig)
        {
            allowSurfaceClimb = !allowSurfaceClimb;
            cfg.allowSurfaceClimb = allowSurfaceClimb;
            saveConfig(cfg);
            if (!allowSurfaceClimb)
                for (auto &c : cats)
                {
                    c.isSurfaceClimbing = false;
                    c.chosenWallSide = 0;
                }
            surfaceTrig = true;
        }
        if (!surfNow)
            surfaceTrig = false;

        bool skinNow = ctrlAltA && (screen.isKeyDown('5') || screen.isKeyDown(VK_NUMPAD5));
        if (skinNow && !skinTrig)
        {
            currentSkinIdx = (currentSkinIdx + 1) % getSkinCount();
            cfg.skinIndex = currentSkinIdx;
            saveConfig(cfg);
            skinTrig = true;
        }
        if (!skinNow)
            skinTrig = false;

        bool plusNow = ctrlAltA && (screen.isKeyDown(VK_OEM_PLUS) || screen.isKeyDown(VK_ADD));
        bool minusNow = ctrlAltA && (screen.isKeyDown(VK_OEM_MINUS) || screen.isKeyDown(VK_SUBTRACT));
        if (plusNow || minusNow)
        {
            if (alphaHoldTimer == 0 || (alphaHoldTimer > 15 && alphaHoldTimer % 3 == 0))
            {
                catAlpha = std::max(25, std::min(255, catAlpha + (plusNow ? 15 : -15)));
                cfg.catAlpha = catAlpha;
                saveConfig(cfg);
            }
            alphaHoldTimer++;
        }
        else
            alphaHoldTimer = 0;

        bool effNow = ctrlAltA && (screen.isKeyDown('6') || screen.isKeyDown(VK_NUMPAD6));
        if (effNow && !effectTrig)
        {
            cycleEffect();
            effectTrig = true;
        }
        if (!effNow)
            effectTrig = false;

        bool upNow = ctrlAltA && screen.isKeyDown(VK_UP);
        if (upNow && !scaleUpTrig && scale < 10)
        {
            int oldSize = catSize;
            scale++;
            catSize = 16 * scale;
            for (auto &y : yarns)
                y.size = std::max(24, scale * 7);
            for (auto &c : cats)
            {
                c.y = (c.y + oldSize) - catSize;
                c.x = (c.x + oldSize / 2.0f) - catSize / 2.0f;
            }
            cfg.scale = scale;
            saveConfig(cfg);
            scaleUpTrig = true;
        }
        if (!upNow)
            scaleUpTrig = false;

        bool downNow = ctrlAltA && screen.isKeyDown(VK_DOWN);
        if (downNow && !scaleDownTrig && scale > 2)
        {
            int oldSize = catSize;
            scale--;
            catSize = 16 * scale;
            for (auto &y : yarns)
                y.size = std::max(24, scale * 7);
            for (auto &c : cats)
            {
                c.y = (c.y + oldSize) - catSize;
                c.x = (c.x + oldSize / 2.0f) - catSize / 2.0f;
            }
            cfg.scale = scale;
            saveConfig(cfg);
            scaleDownTrig = true;
        }
        if (!downNow)
            scaleDownTrig = false;
        bool addNow = ctrlAltA && screen.isKeyDown(VK_RIGHT);
        if (addNow && !addCatTrig)
        {
            addOneCat();
            addCatTrig = true;
        }
        if (!addNow)
            addCatTrig = false;
        bool remNow = ctrlAltA && screen.isKeyDown(VK_LEFT);
        if (remNow && !remCatTrig)
        {
            removeOneCat();
            remCatTrig = true;
        }
        if (!remNow)
            remCatTrig = false;
        bool sitNow = ctrlAltA && screen.isKeyDown('S');
        if (sitNow && !sitTrig && !isHidden)
        {
            followMouse = !followMouse;
            if (!followMouse)
            {
                thiefCatIdx = -1;
                autonomousLife = false;
            }
            for (auto &c : cats)
                c.isSleeping = false;
            sitTrig = true;
        }
        if (!sitNow)
            sitTrig = false;
        bool allHiddenOffscreen = true;
        for (const auto &c : cats)
            if (c.x <= screen.getWidth() + 20)
            {
                allHiddenOffscreen = false;
                break;
            }
        if (isHidden && allHiddenOffscreen)
        {
            if (!currentClickThrough)
            {
                screen.setClickThrough(true);
                currentClickThrough = true;
            }
            if (!screenClearedWhileHidden)
            {
                screen.clear();
                screen.present();
                screenClearedWhileHidden = true;
            }
            continue;
        }
        float sizeMult = scale / 4.0f;
        float moveSpeed = 8.5f * sizeMult;
        float jumpPower = -11.8f * std::sqrt(sizeMult);
        float sideClimbSpeed = 5.2f * sizeMult;
        float surfaceClimbSpeed = sideClimbSpeed * 0.45f;
        POINT mouse = screen.getMousePos();
        bool lmbPressed = screen.isKeyPressed(VK_LBUTTON);
        bool lmbDown = screen.isKeyDown(VK_LBUTTON);
        animTimer++;
        if (std::abs(mouse.x - prevMouse.x) > 3 || std::abs(mouse.y - prevMouse.y) > 3)
        {
            mouseIdleFrames = 0;
            if (!autonomousLife)
                for (auto &c : cats)
                    c.isSleeping = false;
        }
        else
            mouseIdleFrames++;
        bool hoveringAnyCat = false;
        if (!isHidden && thiefCatIdx == -1)
        {
            for (const auto &c : cats)
            {
                if (mouse.x >= c.x && mouse.x <= c.x + catSize && mouse.y >= c.y && mouse.y <= c.y + catSize)
                {
                    hoveringAnyCat = true;
                    break;
                }
            }
        }
        bool shouldBlockClicks = (!isHidden && (draggedCatIdx != -1 || (hoveringAnyCat && !lmbDown)));
        if (shouldBlockClicks && currentClickThrough)
        {
            screen.setClickThrough(false);
            currentClickThrough = false;
        }
        else if (!shouldBlockClicks && !currentClickThrough)
        {
            screen.setClickThrough(true);
            currentClickThrough = true;
        }
        if (!currentClickThrough)
            screen.setClickThrough(true);
        BoxList boxes = getWindowBoxes(screen.getWidth(), screen.getHeight());
        // Физика всех клубков ниток (по одному на каждого котика)
        if (yarnMode && !isHidden)
        {
            while (yarns.size() < cats.size())
                yarns.push_back(spawnYarnForIndex(yarns.size()));
            while (yarns.size() > cats.size())
                yarns.pop_back();
            for (size_t yi = 0; yi < yarns.size(); ++yi)
            {
                Yarn &y = yarns[yi];
                float prevYarnBottom = y.y + y.size;
                y.x += y.velX;
                y.y += y.velY;
                y.velY = std::min(18.0f, y.velY + 0.7f);
                y.velX *= 0.992f;
                if (y.x < 5.0f)
                {
                    y.x = 5.0f;
                    y.velX = std::abs(y.velX) * 0.8f;
                }
                if (y.x + y.size > screen.getWidth() - 5.0f)
                {
                    y.x = (float)(screen.getWidth() - y.size - 5);
                    y.velX = -std::abs(y.velX) * 0.8f;
                }
                float yarnCenterX = y.x + y.size / 2.0f, newYarnBottom = y.y + y.size;
                for (const auto &b : boxes)
                {
                    if (yarnCenterX >= b.left && yarnCenterX <= b.right && prevYarnBottom <= b.top + 14 && newYarnBottom >= b.top && y.velY >= 0)
                    {
                        if (!b.isFloor && !isWindowPhysicallyAt(b.hwnd, (int)yarnCenterX, b.top + 5))
                            continue;
                        y.y = (float)(b.top - y.size);
                        y.velY = (y.velY > 3.0f) ? -y.velY * 0.55f : 0.0f;
                        break;
                    }
                }
                for (size_t i = 0; i < cats.size(); ++i)
                {
                    if ((int)i == draggedCatIdx)
                        continue;
                    float cx = cats[i].x + catSize / 2.0f, cy = cats[i].y + catSize / 2.0f;
                    if (std::abs(cx - yarnCenterX) < (catSize + y.size) * 0.45f && std::abs(cy - (y.y + y.size / 2.0f)) < (catSize + y.size) * 0.45f)
                    {
                        y.velX = ((yarnCenterX >= cx) ? 1.0f : -1.0f) * (7.0f + (rng() % 6));
                        y.velY = -6.0f - (rng() % 5);
                        cats[i].isSleeping = false;
                        if (rng() % 4 == 0)
                            cats[i].loveTimer = 35;
                    }
                }
            }
        }
        if (!isHidden)
        {
            if (lmbPressed && draggedCatIdx == -1 && thiefCatIdx == -1)
            {
                for (int i = (int)cats.size() - 1; i >= 0; --i)
                {
                    if (mouse.x >= cats[i].x && mouse.x <= cats[i].x + catSize && mouse.y >= cats[i].y && mouse.y <= cats[i].y + catSize)
                    {
                        draggedCatIdx = i;
                        dragOffsetX = mouse.x - cats[i].x;
                        dragOffsetY = mouse.y - cats[i].y;
                        dragStartMouse = mouse;
                        cats[i].isClimbing = cats[i].isSurfaceClimbing = cats[i].isSleeping = cats[i].onGround = false;
                        cats[i].ledgeVaultFrames = 0;
                        break;
                    }
                }
            }
            if (draggedCatIdx >= 0 && draggedCatIdx < (int)cats.size())
            {
                Cat &dc = cats[draggedCatIdx];
                if (lmbDown)
                {
                    float newX = std::max(0.0f, std::min((float)(screen.getWidth() - catSize), mouse.x - dragOffsetX));
                    float newY = std::max(0.0f, std::min((float)(floorY - catSize), mouse.y - dragOffsetY));
                    dc.velX = newX - dc.x;
                    dc.velY = newY - dc.y;
                    if (std::abs(dc.velX) > 1.5f)
                        dc.facingRight = (dc.velX > 0);
                    dc.x = newX;
                    dc.y = newY;
                    dc.onGround = false;
                }
                else
                {
                    if (std::abs(mouse.x - dragStartMouse.x) + std::abs(mouse.y - dragStartMouse.y) < 8)
                    {
                        dc.loveTimer = 60;
                        dc.velY = jumpPower * 0.6f;
                        dc.velX = 0.0f;
                    }
                    else
                    {
                        dc.velX = std::max(-15.0f, std::min(15.0f, (float)(mouse.x - prevMouse.x) * 0.5f));
                        dc.velY = std::max(-15.0f, std::min(15.0f, (float)(mouse.y - prevMouse.y) * 0.5f));
                    }
                    draggedCatIdx = -1;
                }
            }
        }
        else
            draggedCatIdx = -1;
        if (stealCursorMode && !isHidden && followMouse && !yarnMode && draggedCatIdx == -1)
        {
            if (thiefCatIdx >= 0 && thiefCatIdx < (int)cats.size() && lastSetMousePos.x != -1 &&
                (std::abs(mouse.x - lastSetMousePos.x) > 45 || std::abs(mouse.y - lastSetMousePos.y) > 45))
                thiefCatIdx = -1;
            if (thiefCatIdx == -1)
            {
                for (size_t i = 0; i < cats.size(); ++i)
                {
                    if (cats[i].x > screen.getWidth() - catSize)
                        continue;
                    float cx = cats[i].x + catSize / 2.0f, cy = cats[i].y + catSize / 2.0f;
                    if (std::abs(mouse.x - cx) < catSize * 0.6f && std::abs(mouse.y - cy) < catSize * 0.6f)
                    {
                        thiefCatIdx = (int)i;
                        playTimer = 90 + (rng() % 90);
                        playDir = (cx < screen.getWidth() / 2) ? 1 : -1;
                        cats[i].loveTimer = 40;
                        cats[i].isSleeping = false;
                        break;
                    }
                }
            }
            if (thiefCatIdx >= 0 && thiefCatIdx < (int)cats.size())
            {
                Cat &thief = cats[thiefCatIdx];
                if (--playTimer <= 0 || thief.x < 40 || thief.x > screen.getWidth() - catSize - 40)
                {
                    playDir = -playDir;
                    playTimer = 70 + (rng() % 90);
                    if (thief.onGround && (rng() % 2 == 0))
                    {
                        thief.velY = jumpPower * 0.85f;
                        thief.onGround = false;
                    }
                }
                int holdX = std::max(5, std::min(screen.getWidth() - 5, (int)(thief.x + (playDir > 0 ? catSize * 0.85f : catSize * 0.15f))));
                int holdY = std::max(5, std::min(floorY - 5, (int)(thief.y + catSize * 0.55f)));
                screen.moveMouse(holdX, holdY);
                lastSetMousePos = {holdX, holdY};
                mouse = lastSetMousePos;
            }
            else
                lastSetMousePos = {-1, -1};
        }
        else
        {
            thiefCatIdx = -1;
            lastSetMousePos = {-1, -1};
        }
        for (size_t i = 0; i < cats.size(); ++i)
        {
            if ((int)i == draggedCatIdx)
                continue;
            Cat &c = cats[i];
            if (c.jumpCooldown > 0)
                c.jumpCooldown--;
            if (c.climbCooldown > 0)
                c.climbCooldown--;
            c.isClimbing = c.isSurfaceClimbing = false;
            if (!c.onGround)
                c.velX *= 0.96f;
            if (c.ledgeVaultFrames > 0)
            {
                c.ledgeVaultFrames--;
                c.x += c.facingRight ? (moveSpeed * 0.85f) : -(moveSpeed * 0.85f);
                c.y -= (sideClimbSpeed * 0.35f);
                c.velY = 0.0f;
                c.onGround = false;
                if (c.ledgeVaultFrames == 0)
                {
                    c.y = (float)(c.currentPlatform.top - catSize);
                    c.onGround = true;
                    c.climbCooldown = 12;
                }
                continue;
            }
            if (isHidden)
            {
                c.isSleeping = false;
                c.facingRight = true;
                c.velX = 8.5f * std::max(1.0f, sizeMult);
                c.x += c.velX;
                continue;
            }
            if (c.x > screen.getWidth() - catSize - 25)
            {
                c.isSleeping = false;
                c.facingRight = false;
                c.velX = -std::max(6.0f, moveSpeed);
                c.x += c.velX;
                continue;
            }
            if (stealCursorMode && (int)i == thiefCatIdx)
            {
                c.isSleeping = false;
                c.facingRight = (playDir > 0);
                float step = playDir * (moveSpeed * 1.15f), nextCenterX = c.x + catSize / 2.0f + step;
                if (c.onGround && (nextCenterX < c.currentPlatform.left + 8 || nextCenterX > c.currentPlatform.right - 8))
                {
                    if (rng() % 2 == 0)
                    {
                        c.velY = jumpPower;
                        c.onGround = false;
                        c.x += step;
                        c.velX = step;
                    }
                    else
                        playDir = -playDir;
                }
                else
                {
                    c.x += step;
                    c.velX = step;
                }
                continue;
            }
            float catCenterX = c.x + catSize / 2.0f, catBottomY = c.y + catSize;
            float goalX = (float)mouse.x, goalY = (float)mouse.y;
            bool activeChase = followMouse;
            // Каждый котик гонится за СВОИМ клубком yarns[i]!
            if (yarnMode && i < yarns.size())
            {
                goalX = yarns[i].x + yarns[i].size / 2.0f;
                goalY = yarns[i].y + yarns[i].size;
                activeChase = true;
                c.isSleeping = false;
            }
            else if (autonomousLife)
            {
                activeChase = true;
                if (--c.autoDecisionTimer <= 0)
                {
                    int action = rng() % 10;
                    if (action < 3 && c.onGround)
                    {
                        c.isSleeping = true;
                        c.autoDecisionTimer = 180 + (rng() % 240);
                    }
                    else if (action < 5 && cats.size() > 1)
                    {
                        c.isSleeping = false;
                        size_t friendIdx = (i + 1) % cats.size();
                        c.autoTargetX = cats[friendIdx].x + catSize / 2.0f;
                        c.autoDecisionTimer = 120;
                        if (std::abs(catCenterX - c.autoTargetX) < catSize * 1.2f)
                        {
                            c.loveTimer = 50;
                            cats[friendIdx].loveTimer = 50;
                        }
                    }
                    else
                    {
                        c.isSleeping = false;
                        c.autoTargetX = (float)(60 + rng() % (screen.getWidth() - 120));
                        c.autoDecisionTimer = 100 + (rng() % 160);
                        if (c.onGround && (rng() % 3 == 0))
                        {
                            c.velY = jumpPower;
                            c.onGround = false;
                        }
                    }
                }
                goalX = c.autoTargetX;
                goalY = catBottomY;
            }
            else if (mouseIdleFrames > 600 && c.onGround)
                c.isSleeping = true;
            if (c.isSleeping)
            {
                c.velX = 0.0f;
                continue;
            }
            float distYToGoal = goalY - catBottomY;
            float formationOffset = (cats.size() > 1 && !yarnMode && !autonomousLife) ? (float(i) - float(cats.size() - 1) / 2.0f) * 4.0f : 0.0f;
            float targetX = goalX + formationOffset;
            bool headingToWall = false;
            if (activeChase && distYToGoal < -35.0f)
            {
                WindowBox *targetRoof = nullptr;
                int lowestRoofTop = -99999;
                for (auto &b : boxes)
                {
                    if (!b.isFloor && b.top < catBottomY - 15 && b.top > goalY - 10 && isWindowPhysicallyAt(b.hwnd, (b.left + b.right) / 2, b.top + 6) && b.top > lowestRoofTop)
                    {
                        lowestRoofTop = b.top;
                        targetRoof = &b;
                    }
                }
                if (targetRoof != nullptr)
                {
                    headingToWall = true;
                    int leftWall = std::max(5, targetRoof->left), rightWall = std::min(screen.getWidth() - 5, targetRoof->right);
                    float distToLeft = std::abs(catCenterX - leftWall), distToRight = std::abs(catCenterX - rightWall), heightToClimb = catBottomY - targetRoof->top;
                    if (c.targetRoofHwnd != targetRoof->hwnd)
                    {
                        c.targetRoofHwnd = targetRoof->hwnd;
                        c.chosenWallSide = 0;
                    }
                    bool canClimbLeft = (targetRoof->left >= 15), canClimbRight = (targetRoof->right <= screen.getWidth() - 15);
                    float timeViaLeft = canClimbLeft ? ((distToLeft + std::abs(goalX - leftWall)) / moveSpeed + heightToClimb / sideClimbSpeed) : 999999.0f;
                    float timeViaRight = canClimbRight ? ((distToRight + std::abs(goalX - rightWall)) / moveSpeed + heightToClimb / sideClimbSpeed) : 999999.0f;
                    float bestSideTime = std::min(timeViaLeft, timeViaRight);
                    float timeViaSurface = allowSurfaceClimb ? (std::abs(goalX - catCenterX) / moveSpeed + heightToClimb / surfaceClimbSpeed) : 999999.0f;
                    if (c.chosenWallSide == 2 && !allowSurfaceClimb)
                        c.chosenWallSide = 0;
                    if (c.chosenWallSide == 0)
                        c.chosenWallSide = (allowSurfaceClimb && timeViaSurface < bestSideTime * 0.85f) ? 2 : ((timeViaLeft < timeViaRight) ? -1 : 1);
                    else if (c.chosenWallSide != 2)
                    {
                        if (canClimbLeft && !canClimbRight)
                            c.chosenWallSide = -1;
                        else if (canClimbRight && !canClimbLeft)
                            c.chosenWallSide = 1;
                        else if (c.chosenWallSide == -1 && distToRight + 80.0f < distToLeft)
                            c.chosenWallSide = 1;
                        else if (c.chosenWallSide == 1 && distToLeft + 80.0f < distToRight)
                            c.chosenWallSide = -1;
                    }
                    if (c.chosenWallSide == -1)
                        targetX = (float)(leftWall + 4.0f);
                    else if (c.chosenWallSide == 1)
                        targetX = (float)(rightWall - 4.0f);
                    else
                        targetX = goalX + formationOffset;
                }
                else
                {
                    c.chosenWallSide = 0;
                    c.targetRoofHwnd = nullptr;
                }
            }
            else
            {
                c.chosenWallSide = 0;
                c.targetRoofHwnd = nullptr;
            }
            float distX = targetX - catCenterX, stopRadius = std::max(12.0f, moveSpeed * 1.5f);
            if (activeChase)
            {
                WindowBox *wallBox = nullptr;
                bool wallOnRight = false, climbingSurfaceNow = false;
                if (c.climbCooldown == 0)
                {
                    for (auto &b : boxes)
                    {
                        if (b.isFloor)
                            continue;
                        if (catBottomY > b.top + 6 && c.y < b.bottom - 4)
                        {
                            float grabRange = !c.onGround ? (moveSpeed + 16.0f) : (moveSpeed + 10.0f);
                            int checkY = std::max(b.top + 4, std::min(b.bottom - 4, (int)(c.y + catSize / 2)));
                            if (distX > 2.0f && catCenterX <= b.left + 6 && std::abs((c.x + catSize) - b.left) <= grabRange && isWindowPhysicallyAt(b.hwnd, b.left + 4, checkY))
                            {
                                wallBox = &b;
                                wallOnRight = true;
                                break;
                            }
                            if (distX < -2.0f && catCenterX >= b.right - 6 && std::abs(c.x - b.right) <= grabRange && isWindowPhysicallyAt(b.hwnd, b.right - 4, checkY))
                            {
                                wallBox = &b;
                                wallOnRight = false;
                                break;
                            }
                        }
                    }
                    bool wantSurfaceUp = (distYToGoal < -25.0f && (c.chosenWallSide == 2 || std::abs(distX) <= stopRadius * 1.5f));
                    bool wantSurfaceDown = (c.onGround && !c.currentPlatform.isFloor && goalY > c.currentPlatform.top + 25.0f && goalX >= c.currentPlatform.left + 8 && goalX <= c.currentPlatform.right - 8);
                    bool holdingWindow = (!c.onGround && c.velY >= 0.0f && goalY < c.currentPlatform.top - 10.0f);
                    if (wallBox == nullptr && allowSurfaceClimb && (wantSurfaceUp || wantSurfaceDown || holdingWindow))
                    {
                        for (auto &b : boxes)
                        {
                            if (!b.isFloor && catCenterX > b.left + 8 && catCenterX < b.right - 8 && catBottomY >= b.top - 4 && c.y < b.bottom + 10 && goalY <= b.bottom - 5)
                            {
                                int checkY = std::max(b.top + 4, std::min(b.bottom - 4, (int)(c.y + catSize / 2)));
                                if (isWindowPhysicallyAt(b.hwnd, (int)catCenterX, checkY))
                                {
                                    wallBox = &b;
                                    climbingSurfaceNow = true;
                                    if (wantSurfaceDown && c.onGround)
                                    {
                                        c.y = (float)(b.top - catSize + 10);
                                        c.onGround = false;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                if (wallBox != nullptr)
                {
                    if (climbingSurfaceNow)
                    {
                        bool wantLeaveSide = (goalX < wallBox->left - 15.0f) || (goalX > wallBox->right + 15.0f);
                        if (goalY > catBottomY + 45.0f)
                        {
                            c.isClimbing = c.isSurfaceClimbing = false;
                            c.climbCooldown = 25;
                            c.chosenWallSide = 0;
                        }
                        else
                        {
                            c.onGround = false;
                            c.velY = 0.0f;
                            float vertDiff = std::max((float)wallBox->top - catSize, goalY - catSize * 0.5f) - c.y;
                            float horizDiff = (goalX + formationOffset) - catCenterX;
                            bool moved = false;
                            if (std::abs(vertDiff) > 6.0f)
                            {
                                c.y += (vertDiff > 0 ? 1.0f : -1.0f) * std::min(surfaceClimbSpeed, std::abs(vertDiff) * 0.4f);
                                moved = true;
                            }
                            if (std::abs(horizDiff) > 8.0f)
                            {
                                c.facingRight = (horizDiff > 0);
                                float hStep = (horizDiff > 0 ? 1.0f : -1.0f) * std::min(surfaceClimbSpeed * 1.1f, std::abs(horizDiff) * 0.4f);
                                c.x = wantLeaveSide ? (c.x + hStep) : std::max((float)wallBox->left, std::min((float)(wallBox->right - catSize), c.x + hStep));
                                c.velX = hStep;
                                moved = true;
                            }
                            else
                                c.velX = 0.0f;
                            c.isClimbing = c.isSurfaceClimbing = moved;
                            if (c.y + catSize <= wallBox->top + 10)
                            {
                                c.y = (float)(wallBox->top - catSize);
                                c.onGround = true;
                                c.isClimbing = c.isSurfaceClimbing = false;
                                c.currentPlatform = *wallBox;
                                c.climbCooldown = 15;
                                c.chosenWallSide = 0;
                            }
                        }
                    }
                    else
                    {
                        c.facingRight = wallOnRight;
                        if (goalY <= wallBox->top + 30 || !c.onGround)
                        {
                            c.isClimbing = true;
                            c.isSurfaceClimbing = false;
                            c.onGround = false;
                            c.velY = c.velX = 0.0f;
                            c.y -= sideClimbSpeed;
                            float targetWallX = wallOnRight ? (float)(wallBox->left - catSize) : (float)wallBox->right;
                            c.x += (targetWallX - c.x) * 0.45f;
                            if (c.y + catSize <= wallBox->top + 10)
                            {
                                c.isClimbing = false;
                                c.currentPlatform = *wallBox;
                                c.ledgeVaultFrames = 6;
                                c.chosenWallSide = 0;
                            }
                        }
                        else
                            c.velX *= 0.6f;
                    }
                }
                else
                {
                    float desiredVelX = (std::abs(distX) > stopRadius) ? ((distX > 0 ? 1.0f : -1.0f) * moveSpeed * std::max(0.25f, std::min(1.0f, (std::abs(distX) - stopRadius) / 40.0f))) : 0.0f;
                    c.velX += (desiredVelX - c.velX) * (c.onGround ? 0.45f : 0.18f);
                    if (std::abs(c.velX) < 0.15f)
                        c.velX = 0.0f;
                    if (std::abs(c.velX) > 0.3f)
                    {
                        c.facingRight = (c.velX > 0);
                        float nextCenterX = catCenterX + c.velX;
                        bool atEdge = (nextCenterX < c.currentPlatform.left + 8) || (nextCenterX > c.currentPlatform.right - 8);
                        if (c.onGround && atEdge)
                        {
                            if (headingToWall && c.jumpCooldown == 0)
                            {
                                c.velY = jumpPower;
                                c.velX *= 1.15f;
                                c.onGround = false;
                                c.jumpCooldown = 20;
                                c.x += c.velX;
                            }
                            else if (distYToGoal > 45.0f)
                            {
                                c.x += c.velX;
                                c.onGround = false;
                            }
                            else
                                c.velX = 0.0f;
                        }
                        else if (c.onGround)
                            c.x += c.velX;
                    }
                    else if (distYToGoal < -40.0f * sizeMult && distYToGoal > -140.0f * sizeMult && c.onGround && c.jumpCooldown == 0)
                    {
                        c.velY = jumpPower * 1.15f;
                        c.onGround = false;
                        c.jumpCooldown = 25;
                    }
                }
            }
            else
            {
                c.velX *= 0.6f;
                if (std::abs(c.velX) < 0.15f)
                    c.velX = 0.0f;
            }
        }
        if (!isHidden && cats.size() > 1)
        {
            float minSep = catSize * 0.78f;
            for (int iter = 0; iter < 3; ++iter)
            {
                for (size_t i = 0; i < cats.size(); ++i)
                {
                    if ((int)i == draggedCatIdx || cats[i].isSleeping)
                        continue;
                    for (size_t j = i + 1; j < cats.size(); ++j)
                    {
                        if ((int)j == draggedCatIdx || cats[j].isSleeping || cats[i].ledgeVaultFrames > 0 || cats[j].ledgeVaultFrames > 0)
                            continue;
                        if (cats[i].x > screen.getWidth() - catSize || cats[j].x > screen.getWidth() - catSize)
                            continue;
                        if (std::abs(cats[i].y - cats[j].y) < catSize * 0.65f)
                        {
                            float dx = cats[j].x - cats[i].x, absDx = std::abs(dx);
                            if (absDx < minSep)
                            {
                                float overlap = (minSep - absDx) * 0.5f, dir = (dx >= 0.0f) ? 1.0f : -1.0f;
                                cats[i].x = std::max(0.0f, std::min((float)(screen.getWidth() - catSize), cats[i].x - dir * overlap));
                                cats[j].x = std::max(0.0f, std::min((float)(screen.getWidth() - catSize), cats[j].x + dir * overlap));
                            }
                        }
                    }
                }
            }
        }
        for (size_t i = 0; i < cats.size(); ++i)
        {
            if ((int)i == draggedCatIdx)
                continue;
            Cat &c = cats[i];
            if (c.ledgeVaultFrames > 0)
                continue;
            float prevBottomY = c.y + catSize, catCenterX = c.x + catSize / 2.0f;
            if (!c.onGround && !c.isClimbing)
            {
                c.x = std::max(0.0f, std::min((float)(screen.getWidth() - catSize), c.x + c.velX));
                c.y += c.velY;
                c.velY = std::min(20.0f, c.velY + 0.85f);
            }
            else if (c.onGround)
            {
                bool stillSupported = false;
                for (const auto &b : boxes)
                {
                    if (std::abs(b.top - prevBottomY) <= 8 && catCenterX >= b.left - 4 && catCenterX <= b.right + 4 && (b.isFloor || isWindowPhysicallyAt(b.hwnd, (int)catCenterX, b.top + 5)))
                    {
                        c.currentPlatform = b;
                        c.y = (float)(b.top - catSize);
                        stillSupported = true;
                        break;
                    }
                }
                if (!stillSupported)
                {
                    for (size_t j = 0; j < cats.size(); ++j)
                    {
                        if (i == j || (int)j == draggedCatIdx)
                            continue;
                        float otherHeadY = cats[j].y + catSize * 0.25f;
                        if (std::abs(otherHeadY - prevBottomY) <= 10 && std::abs(catCenterX - (cats[j].x + catSize / 2.0f)) <= catSize * 0.65f)
                        {
                            c.y = otherHeadY - catSize;
                            c.currentPlatform = {nullptr, (int)cats[j].x, (int)(cats[j].x + catSize), (int)otherHeadY, (int)(cats[j].y + catSize), false};
                            stillSupported = true;
                            break;
                        }
                    }
                }
                if (!stillSupported)
                {
                    c.onGround = false;
                    c.velY = 1.0f;
                }
            }
            if (!c.onGround && !c.isClimbing && c.velY >= 0)
            {
                float newBottomY = c.y + catSize, bestTop = 999999.0f;
                WindowBox landedBox = c.currentPlatform;
                bool landed = false;
                for (const auto &b : boxes)
                {
                    if (c.x + catSize * 0.7f >= b.left && c.x + catSize * 0.3f <= b.right && prevBottomY <= b.top + 16 && newBottomY >= b.top)
                    {
                        if (!b.isFloor && !isWindowPhysicallyAt(b.hwnd, (int)catCenterX, b.top + 5))
                            continue;
                        if (!b.isFloor && !isHidden && followMouse && !autonomousLife && mouse.y > b.top + 45 && std::abs(b.top - c.currentPlatform.top) > 10)
                            continue;
                        if (b.top < bestTop)
                        {
                            bestTop = (float)b.top;
                            landedBox = b;
                            landed = true;
                        }
                    }
                }
                if (!isHidden)
                {
                    for (size_t j = 0; j < cats.size(); ++j)
                    {
                        if (i == j || (int)j == draggedCatIdx)
                            continue;
                        float otherHeadY = cats[j].y + catSize * 0.25f;
                        if (std::abs(catCenterX - (cats[j].x + catSize / 2.0f)) <= catSize * 0.6f && prevBottomY <= otherHeadY + 14 && newBottomY >= otherHeadY && otherHeadY < bestTop)
                        {
                            bestTop = otherHeadY;
                            landedBox = {nullptr, (int)cats[j].x, (int)(cats[j].x + catSize), (int)otherHeadY, (int)(cats[j].y + catSize), false};
                            landed = true;
                        }
                    }
                }
                if (landed)
                {
                    c.y = bestTop - catSize;
                    c.velY = c.velX = 0.0f;
                    c.onGround = true;
                    c.currentPlatform = landedBox;
                }
            }
        }
        if (!currentClickThrough)
            screen.setClickThrough(false);
        screen.clear();

        if (!isHidden)
        {
            effects.updateAndDraw(screen, boxes, cats, catSize, jumpPower, animTimer, (float)(mouse.x - prevMouse.x), rng);
        }

        const CatSkinSet &activeSkin = getSkinSet(currentSkinIdx);
        if (yarnMode && !isHidden)
        {
            CatPalette defaultYarnPal = {"Default", {240, 45, 75}, {255, 255, 255}, {255, 255, 255}};
            for (size_t yi = 0; yi < yarns.size(); ++yi)
            {
                const Yarn &y = yarns[yi];
                const CatPalette &pal = cats.empty() ? defaultYarnPal : cats[yi % cats.size()].palette;
                drawCatSprite(screen, (int)y.x, (int)y.y, std::max(2, y.size / 8), ((int)(y.x / 10) % 2 == 0), CatSprites::YarnBall, pal, 255);
            }
        }
        for (size_t i = 0; i < cats.size(); ++i)
        {
            Cat &c = cats[i];
            int localAnim = animTimer + c.animOffset;
            bool movingVisual = (std::abs(c.velX) > 0.35f);
            const Sprite *currentSprite = activeSkin.Idle;
            if ((int)i == draggedCatIdx)
                currentSprite = activeSkin.Grabbed;
            else if (c.isSleeping)
                currentSprite = activeSkin.Sleep;
            else if (c.isClimbing || c.ledgeVaultFrames > 0)
                currentSprite = ((localAnim / (c.isSurfaceClimbing ? 9 : 5)) % 2 == 0) ? activeSkin.Climb1 : activeSkin.Climb2;
            else if (!c.onGround)
                currentSprite = (c.velY < 0) ? activeSkin.Jump : activeSkin.Fall;
            else if (movingVisual && (localAnim / 6) % 2 == 0)
                currentSprite = activeSkin.Walk;
            else if (!movingVisual && (localAnim % 180) < 10)
                currentSprite = activeSkin.Blink;
            drawCatSprite(screen, (int)c.x, (int)c.y, scale, !c.facingRight, *currentSprite, c.palette, (uint8_t)catAlpha);
            if (c.isSleeping && !isHidden)
            {
                int zPhase = (localAnim / 25) % 3;
                std::string zText = (zPhase == 0) ? "z" : (zPhase == 1 ? "zZ" : "zZz");
                screen.drawText((int)(c.x + catSize * 0.65f), (int)(c.y + catSize * 0.25f) - (localAnim % 25) / 2, zText, 180, 210, 255, std::max(12, scale * 3), (uint8_t)catAlpha);
            }
            if (c.loveTimer > 0 && !isHidden)
            {
                c.loveTimer--;
                drawCatSprite(screen, (int)c.x + (5 * scale), (int)c.y - (8 * scale) - (60 - c.loveTimer) / 2, std::max(2, scale - 1), false, CatSprites::Heart, c.palette, (uint8_t)catAlpha);
            }
        }
        if (!isHidden && showHud)
        {
            std::string m1 = stealCursorMode ? "ON" : "OFF", m2 = yarnMode ? "ON" : "OFF", m3 = autonomousLife ? "ON" : "OFF", m4 = allowSurfaceClimb ? "ON" : "OFF";
            std::string hud = "[Ctrl+Alt+A] 1:Steal(" + m1 + ") 2:Yarns(" + m2 + ") 3:Auto(" + m3 + ") 4:Claws(" + m4 + ") 5:Skin(" + activeSkin.skinName + ") 6:FX(" + effects.getModeName() + ") | Arrows | E:Hide | S:Sit | H:HUD | End:Exit";
            screen.drawText(15, screen.getHeight() - 75, hud, 210, 215, 230, 14, 190);
        }
        screen.present();
        prevMouse = mouse;
    }
    Shell_NotifyIconA(NIM_DELETE, &nid);
    DestroyWindow(trayHwnd);
    return 0;
}