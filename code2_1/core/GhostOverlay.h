#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#include <vector>
#include <string>
#include <cmath>
#include <cstdint>
#include <cstdio>

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

class GhostOverlay
{
private:
    HWND hwnd = nullptr;
    HDC memDC = nullptr;
    HBITMAP memBitmap = nullptr;
    HBITMAP oldBitmap = nullptr;
    uint32_t *pixels = nullptr;

    HDC capDC = nullptr;
    HBITMAP capBitmap = nullptr;
    HBITMAP oldCapBitmap = nullptr;
    uint32_t *capPixels = nullptr;
    int capW = 0, capH = 0;

    int virtualLeft = 0;
    int virtualTop = 0;
    int width = 0;
    int height = 0;
    bool running = false;
    bool cursorHidden = false;
    bool prevKeyState[256] = {false};

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
    {
        if (uMsg == WM_DESTROY)
        {
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcA(hwnd, uMsg, wParam, lParam);
    }

public:
    GhostOverlay()
    {
        timeBeginPeriod(1);
        virtualLeft = GetSystemMetrics(SM_XVIRTUALSCREEN);
        virtualTop = GetSystemMetrics(SM_YVIRTUALSCREEN);
        width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        height = GetSystemMetrics(SM_CYVIRTUALSCREEN);

        HINSTANCE hInstance = GetModuleHandleA(NULL);
        WNDCLASSA wc = {};
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = hInstance;
        wc.lpszClassName = "GhostOverlayMasterClass";
        RegisterClassA(&wc);

        hwnd = CreateWindowExA(
            WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW,
            "GhostOverlayMasterClass", "", WS_POPUP,
            virtualLeft, virtualTop, width, height,
            NULL, NULL, hInstance, NULL);

        SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
        ShowWindow(hwnd, SW_SHOW);

        HDC screenDC = GetDC(NULL);
        memDC = CreateCompatibleDC(screenDC);

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = width;
        bmi.bmiHeader.biHeight = -height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        memBitmap = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, (void **)&pixels, NULL, 0);
        oldBitmap = (HBITMAP)SelectObject(memDC, memBitmap);
        ReleaseDC(NULL, screenDC);

        SetBkMode(memDC, TRANSPARENT);
        running = true;
        clear();
    }

    ~GhostOverlay()
    {
        if (cursorHidden)
            ShowCursor(TRUE);
        timeEndPeriod(1);
        if (capDC)
        {
            SelectObject(capDC, oldCapBitmap);
            DeleteObject(capBitmap);
            DeleteDC(capDC);
        }
        if (memDC)
        {
            SelectObject(memDC, oldBitmap);
            DeleteObject(memBitmap);
            DeleteDC(memDC);
        }
        if (hwnd)
            DestroyWindow(hwnd);
    }

    int getLeft() const { return virtualLeft; }
    int getTop() const { return virtualTop; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }

    void setCaptureVisible(bool visible)
    {
        SetWindowDisplayAffinity(hwnd, visible ? WDA_NONE : WDA_EXCLUDEFROMCAPTURE);
    }

    POINT updateLockedCursor(bool active, int anchorX, int anchorY)
    {
        if (active && !cursorHidden)
        {
            ShowCursor(FALSE);
            cursorHidden = true;
            SetCursorPos(anchorX, anchorY);
            return {0, 0};
        }
        if (!active && cursorHidden)
        {
            ShowCursor(TRUE);
            cursorHidden = false;
            return {0, 0};
        }
        if (!active)
            return {0, 0};

        POINT cur;
        GetCursorPos(&cur);
        SetCursorPos(anchorX, anchorY);
        return {cur.x - anchorX, cur.y - anchorY};
    }

    void setClickThrough(bool enable)
    {
        LONG exStyle = GetWindowLongA(hwnd, GWL_EXSTYLE);
        if (enable)
            exStyle |= WS_EX_TRANSPARENT;
        else
            exStyle &= ~WS_EX_TRANSPARENT;
        SetWindowLongA(hwnd, GWL_EXSTYLE, exStyle);
    }

    bool update(int targetFps = 60)
    {
        MSG msg = {};
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                running = false;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        if (targetFps > 0)
            Sleep(1000 / targetFps);
        return running;
    }

    // --- СЧИТЫВАНИЕ ВВОДА ---

    bool isKeyDown(int vKey) const
    {
        return (GetAsyncKeyState(vKey) & 0x8000) != 0;
    }

    bool isKeyPressed(int vKey)
    {
        if (vKey < 0 || vKey >= 256)
            return false;
        bool current = isKeyDown(vKey);
        bool pressed = current && !prevKeyState[vKey];
        prevKeyState[vKey] = current;
        return pressed;
    }

    POINT getMousePos() const
    {
        POINT p;
        GetCursorPos(&p);
        return p;
    }

    // --- СИСТЕМНЫЙ МОНИТОРИНГ ---

    int getCpuUsage()
    {
        static ULARGE_INTEGER lastIdle = {}, lastKernel = {}, lastUser = {};
        FILETIME idleTime, kernelTime, userTime;
        if (!GetSystemTimes(&idleTime, &kernelTime, &userTime))
            return 0;

        ULARGE_INTEGER idle, kernel, user;
        idle.LowPart = idleTime.dwLowDateTime;
        idle.HighPart = idleTime.dwHighDateTime;
        kernel.LowPart = kernelTime.dwLowDateTime;
        kernel.HighPart = kernelTime.dwHighDateTime;
        user.LowPart = userTime.dwLowDateTime;
        user.HighPart = userTime.dwHighDateTime;

        ULONGLONG sysDiff = (kernel.QuadPart - lastKernel.QuadPart) + (user.QuadPart - lastUser.QuadPart);
        ULONGLONG idleDiff = idle.QuadPart - lastIdle.QuadPart;

        lastIdle = idle;
        lastKernel = kernel;
        lastUser = user;
        if (sysDiff == 0)
            return 0;
        return int((sysDiff - idleDiff) * 100 / sysDiff);
    }

    int getRamUsage() const
    {
        MEMORYSTATUSEX memInfo;
        memInfo.dwLength = sizeof(MEMORYSTATUSEX);
        GlobalMemoryStatusEx(&memInfo);
        return (int)memInfo.dwMemoryLoad;
    }

    float getUsedRamGB() const
    {
        MEMORYSTATUSEX memInfo;
        memInfo.dwLength = sizeof(MEMORYSTATUSEX);
        GlobalMemoryStatusEx(&memInfo);
        return float(memInfo.ullTotalPhys - memInfo.ullAvailPhys) / (1024.0f * 1024.0f * 1024.0f);
    }

    std::string getCurrentTime() const
    {
        SYSTEMTIME st;
        GetLocalTime(&st);
        char buf[16];
        sprintf_s(buf, "%02d:%02d:%02d", st.wHour, st.wMinute, st.wSecond);
        return std::string(buf);
    }

    // --- ЭМУЛЯЦИЯ МЫШИ И КЛАВИАТУРЫ ---

    void moveMouse(int x, int y)
    {
        SetCursorPos(x, y);
    }

    void moveMouseRelative(int dx, int dy)
    {
        INPUT input = {};
        input.type = INPUT_MOUSE;
        input.mi.dx = dx;
        input.mi.dy = dy;
        input.mi.dwFlags = MOUSEEVENTF_MOVE;
        SendInput(1, &input, sizeof(INPUT));
    }

    void mouseDown(int button = 0)
    {
        INPUT input = {};
        input.type = INPUT_MOUSE;
        if (button == 0)
            input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
        else if (button == 1)
            input.mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
        else if (button == 2)
            input.mi.dwFlags = MOUSEEVENTF_MIDDLEDOWN;
        SendInput(1, &input, sizeof(INPUT));
    }

    void mouseUp(int button = 0)
    {
        INPUT input = {};
        input.type = INPUT_MOUSE;
        if (button == 0)
            input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
        else if (button == 1)
            input.mi.dwFlags = MOUSEEVENTF_RIGHTUP;
        else if (button == 2)
            input.mi.dwFlags = MOUSEEVENTF_MIDDLEUP;
        SendInput(1, &input, sizeof(INPUT));
    }

    void mouseClick(int button = 0, int holdMs = 15)
    {
        mouseDown(button);
        if (holdMs > 0)
            Sleep(holdMs);
        mouseUp(button);
    }

    void mouseScroll(int amount)
    {
        INPUT input = {};
        input.type = INPUT_MOUSE;
        input.mi.dwFlags = MOUSEEVENTF_WHEEL;
        input.mi.mouseData = amount;
        SendInput(1, &input, sizeof(INPUT));
    }

    void keyDown(WORD vKey)
    {
        INPUT input = {};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = vKey;
        input.ki.wScan = MapVirtualKeyA(vKey, MAPVK_VK_TO_VSC);
        input.ki.dwFlags = 0;
        SendInput(1, &input, sizeof(INPUT));
    }

    void keyUp(WORD vKey)
    {
        INPUT input = {};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = vKey;
        input.ki.wScan = MapVirtualKeyA(vKey, MAPVK_VK_TO_VSC);
        input.ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(1, &input, sizeof(INPUT));
    }

    void keyPress(WORD vKey, int holdMs = 15)
    {
        keyDown(vKey);
        if (holdMs > 0)
            Sleep(holdMs);
        keyUp(vKey);
    }

    void typeText(const std::string &text, int delayMs = 10)
    {
        for (char c : text)
        {
            SHORT vk = VkKeyScanA(c);
            if (vk == -1)
                continue;
            WORD keyCode = LOBYTE(vk);
            bool shift = (HIBYTE(vk) & 1) != 0;

            if (shift)
                keyDown(VK_SHIFT);
            keyPress(keyCode, delayMs);
            if (shift)
                keyUp(VK_SHIFT);
        }
    }

    // --- ГРАФИКА, ЗАХВАТ ЭКРАНА И ЗАМЕНА ЦВЕТА ---

    void clear()
    {
        if (pixels)
            memset(pixels, 0, width * height * sizeof(uint32_t));
    }

    void present()
    {
        HDC screenDC = GetDC(NULL);
        POINT ptSrc = {0, 0};
        POINT ptDst = {virtualLeft, virtualTop};
        SIZE wndSize = {width, height};

        BLENDFUNCTION blend = {};
        blend.BlendOp = AC_SRC_OVER;
        blend.BlendFlags = 0;
        blend.SourceConstantAlpha = 255;
        blend.AlphaFormat = AC_SRC_ALPHA;

        UpdateLayeredWindow(hwnd, screenDC, &ptDst, &wndSize, memDC, &ptSrc, 0, &blend, ULW_ALPHA);
        ReleaseDC(NULL, screenDC);
    }

    POINT lockAndReadDelta(int cx, int cy, bool active)
    {
        static bool hidden = false;
        if (active && !hidden)
        {
            ShowCursor(FALSE);
            SetCursorPos(cx, cy);
            hidden = true;
            return {0, 0};
        }
        if (!active && hidden)
        {
            ShowCursor(TRUE);
            hidden = false;
            return {0, 0};
        }
        if (!active)
            return {0, 0};
        POINT cur;
        GetCursorPos(&cur);
        SetCursorPos(cx, cy);
        return {cur.x - cx, cur.y - cy};
    }

    void captureRegion(int x, int y, int w, int h)
    {
        if (w <= 0 || h <= 0)
            return;
        if (w != capW || h != capH)
        {
            if (capDC)
            {
                SelectObject(capDC, oldCapBitmap);
                DeleteObject(capBitmap);
                DeleteDC(capDC);
            }
            HDC screenDC = GetDC(NULL);
            capDC = CreateCompatibleDC(screenDC);
            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = w;
            bmi.bmiHeader.biHeight = -h;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            capBitmap = CreateDIBSection(capDC, &bmi, DIB_RGB_COLORS, (void **)&capPixels, NULL, 0);
            oldCapBitmap = (HBITMAP)SelectObject(capDC, capBitmap);
            ReleaseDC(NULL, screenDC);
            capW = w;
            capH = h;
        }
        HDC screenDC = GetDC(NULL);
        BitBlt(capDC, 0, 0, w, h, screenDC, x, y, SRCCOPY);
        ReleaseDC(NULL, screenDC);
    }

    COLORREF getCapturedPixel(int localX, int localY) const
    {
        if (!capPixels || localX < 0 || localX >= capW || localY < 0 || localY >= capH)
            return 0;
        uint32_t c = capPixels[localY * capW + localX];
        return RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF);
    }
    void replaceColorOnScreen(uint8_t targetR, uint8_t targetG, uint8_t targetB,
                              uint8_t newR, uint8_t newG, uint8_t newB,
                              int tolerance = 25, uint8_t alpha = 255)
    {
        captureRegion(0, 0, width, height);
        uint32_t pr = (newR * alpha) / 255;
        uint32_t pg = (newG * alpha) / 255;
        uint32_t pb = (newB * alpha) / 255;
        uint32_t replacementPixel = (alpha << 24) | (pr << 16) | (pg << 8) | pb;
        int totalPixels = width * height;
        uint32_t *src = capPixels;
        uint32_t *dst = pixels;
        for (int i = 0; i < totalPixels; ++i)
        {
            uint32_t c = src[i];
            int r = (c >> 16) & 0xFF;
            int g = (c >> 8) & 0xFF;
            int b = c & 0xFF;
            if (abs(r - targetR) <= tolerance &&
                abs(g - targetG) <= tolerance &&
                abs(b - targetB) <= tolerance)
            {
                dst[i] = replacementPixel;
            }
            else
            {
                dst[i] = 0;
            }
        }
    }
    void drawInvertedRect(int x, int y, int w, int h, uint8_t a = 255)
    {
        captureRegion(x, y, w, h);
        for (int py = 0; py < h; ++py)
        {
            for (int px = 0; px < w; ++px)
            {
                uint32_t c = capPixels[py * capW + px];
                uint8_t invR = 255 - ((c >> 16) & 0xFF);
                uint8_t invG = 255 - ((c >> 8) & 0xFF);
                uint8_t invB = 255 - (c & 0xFF);
                blendPixel(x + px, y + py, invR, invG, invB, a);
            }
        }
    }
    void drawInvertedCircle(int cx, int cy, int radius, uint8_t a = 255)
    {
        int size = radius * 2 + 1;
        captureRegion(cx - radius, cy - radius, size, size);
        for (int dy = -radius; dy <= radius; ++dy)
        {
            for (int dx = -radius; dx <= radius; ++dx)
            {
                if (dx * dx + dy * dy <= radius * radius)
                {
                    uint32_t c = capPixels[(dy + radius) * capW + (dx + radius)];
                    uint8_t invR = 255 - ((c >> 16) & 0xFF);
                    uint8_t invG = 255 - ((c >> 8) & 0xFF);
                    uint8_t invB = 255 - (c & 0xFF);
                    blendPixel(cx + dx, cy + dy, invR, invG, invB, a);
                }
            }
        }
    }
    void setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
    {
        x -= virtualLeft;
        y -= virtualTop;
        if (x < 0 || x >= width || y < 0 || y >= height)
            return;
        uint32_t pr = (r * a) / 255;
        uint32_t pg = (g * a) / 255;
        uint32_t pb = (b * a) / 255;
        pixels[y * width + x] = (a << 24) | (pr << 16) | (pg << 8) | pb;
    }
    void blendPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    {
        x -= virtualLeft;
        y -= virtualTop;

        if (x < 0 || x >= width || y < 0 || y >= height || a == 0)
            return;
        if (a == 255)
        {
            setPixel(x, y, r, g, b, 255);
            return;
        }
        uint32_t dst = pixels[y * width + x];
        uint8_t dstA = (dst >> 24) & 0xFF;
        uint8_t dstR = (dst >> 16) & 0xFF;
        uint8_t dstG = (dst >> 8) & 0xFF;
        uint8_t dstB = dst & 0xFF;
        uint32_t srcR = (r * a) / 255;
        uint32_t srcG = (g * a) / 255;
        uint32_t srcB = (b * a) / 255;
        uint8_t outA = a + (dstA * (255 - a)) / 255;
        uint8_t outR = srcR + (dstR * (255 - a)) / 255;
        uint8_t outG = srcG + (dstG * (255 - a)) / 255;
        uint8_t outB = srcB + (dstB * (255 - a)) / 255;
        pixels[y * width + x] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
    }
    void drawLine(int x0, int y0, int x1, int y1, uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
    {
        int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
        int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
        int err = dx + dy, e2;
        while (true)
        {
            blendPixel(x0, y0, r, g, b, a);
            if (x0 == x1 && y0 == y1)
                break;
            e2 = 2 * err;
            if (e2 >= dy)
            {
                err += dy;
                x0 += sx;
            }
            if (e2 <= dx)
            {
                err += dx;
                y0 += sy;
            }
        }
    }
    void drawRect(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b, bool filled = false, uint8_t a = 255)
    {
        if (filled)
        {
            for (int py = y; py < y + h; ++py)
                for (int px = x; px < x + w; ++px)
                    blendPixel(px, py, r, g, b, a);
        }
        else
        {
            drawLine(x, y, x + w, y, r, g, b, a);
            drawLine(x, y + h, x + w, y + h, r, g, b, a);
            drawLine(x, y, x, y + h, r, g, b, a);
            drawLine(x + w, y, x + w, y + h, r, g, b, a);
        }
    }
    void drawCircle(int cx, int cy, int radius, uint8_t r, uint8_t g, uint8_t b, bool filled = false, uint8_t a = 255)
    {
        for (int y = -radius; y <= radius; ++y)
        {
            for (int x = -radius; x <= radius; ++x)
            {
                int distSq = x * x + y * y;
                if (filled)
                {
                    if (distSq <= radius * radius)
                        blendPixel(cx + x, cy + y, r, g, b, a);
                }
                else
                {
                    if (abs(distSq - radius * radius) <= radius)
                        blendPixel(cx + x, cy + y, r, g, b, a);
                }
            }
        }
    }
    void drawText(int x, int y, const std::string &text, uint8_t r, uint8_t g, uint8_t b, int fontSize = 20, uint8_t a = 255)
    {
        x -= virtualLeft;
        y -= virtualTop;

        HFONT font = CreateFontA(fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial");
        HFONT oldFont = (HFONT)SelectObject(memDC, font);
        SIZE textSize;
        GetTextExtentPoint32A(memDC, text.c_str(), (int)text.length(), &textSize);
        for (int py = y; py < y + textSize.cy && py < height; ++py)
        {
            for (int px = x; px < x + textSize.cx && px < width; ++px)
            {
                if (px >= 0 && py >= 0)
                    pixels[py * width + px] &= 0x00FFFFFF;
            }
        }
        SetTextColor(memDC, RGB(r, g, b));
        TextOutA(memDC, x, y, text.c_str(), (int)text.length());
        for (int py = y; py < y + textSize.cy && py < height; ++py)
        {
            for (int px = x; px < x + textSize.cx && px < width; ++px)
            {
                if (px >= 0 && py >= 0)
                {
                    uint32_t c = pixels[py * width + px];
                    if ((c & 0x00FFFFFF) != 0 || (r == 0 && g == 0 && b == 0))
                    {
                        uint8_t cr = (c >> 16) & 0xFF;
                        uint8_t cg = (c >> 8) & 0xFF;
                        uint8_t cb = c & 0xFF;
                        if (cr > 0 || cg > 0 || cb > 0)
                            setPixel(px, py, cr, cg, cb, a);
                    }
                }
            }
        }
        SelectObject(memDC, oldFont);
        DeleteObject(font);
    }
};