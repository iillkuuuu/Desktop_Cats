#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <wininet.h>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>

#pragma comment(lib, "wininet.lib")

// Глобальная константа, чтобы main.cpp видел её без префикса пространства имён
inline const std::string CURRENT_VERSION = "3.0";

const std::string GITHUB_RAW_BASE = "https://raw.githubusercontent.com/iillkuuuu/Desktop_Cats/main/app/";
namespace AppSystem
{
    // По умолчанию автообновление выключено до явного согласия пользователя
    inline bool autoUpdate = false;

    inline bool isAutoStartEnabled()
    {
        HKEY hKey;
        if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_READ, &hKey) != ERROR_SUCCESS)
            return false;

        char value[MAX_PATH];
        DWORD valueLength = sizeof(value);
        bool exists = (RegQueryValueExA(hKey, "DesktopCats", NULL, NULL, (LPBYTE)value, &valueLength) == ERROR_SUCCESS);
        RegCloseKey(hKey);
        return exists;
    }

    inline void setAutoStart(bool enable)
    {
        HKEY hKey;
        if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_WRITE, &hKey) != ERROR_SUCCESS)
            return;

        if (enable)
        {
            char exePath[MAX_PATH];
            GetModuleFileNameA(NULL, exePath, MAX_PATH);
            std::string cmd = "\"" + std::string(exePath) + "\"";
            RegSetValueExA(hKey, "DesktopCats", 0, REG_SZ, (const BYTE *)cmd.c_str(), (DWORD)(cmd.size() + 1));
        }
        else
        {
            RegDeleteValueA(hKey, "DesktopCats");
        }
        RegCloseKey(hKey);
    }

    inline std::string downloadString(const std::string &url)
    {
        HINTERNET hInternet = InternetOpenA("DesktopCatsUpdater/2.1", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
        if (!hInternet)
            return "";

        HINTERNET hUrl = InternetOpenUrlA(hInternet, url.c_str(), NULL, 0, INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE, 0);
        if (!hUrl)
        {
            InternetCloseHandle(hInternet);
            return "";
        }

        std::string result;
        char buffer[4096];
        DWORD bytesRead = 0;
        while (InternetReadFile(hUrl, buffer, sizeof(buffer), &bytesRead) && bytesRead > 0)
        {
            result.append(buffer, bytesRead);
        }

        InternetCloseHandle(hUrl);
        InternetCloseHandle(hInternet);
        return result;
    }

    inline bool downloadFile(const std::string &url, const std::string &destPath)
    {
        HINTERNET hInternet = InternetOpenA("DesktopCatsUpdater/2.1", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
        if (!hInternet)
            return false;

        HINTERNET hUrl = InternetOpenUrlA(hInternet, url.c_str(), NULL, 0, INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE, 0);
        if (!hUrl)
        {
            InternetCloseHandle(hInternet);
            return false;
        }

        std::ofstream out(destPath, std::ios::binary);
        if (!out.is_open())
        {
            InternetCloseHandle(hUrl);
            InternetCloseHandle(hInternet);
            return false;
        }

        char buffer[8192];
        DWORD bytesRead = 0;
        bool hasData = false;
        while (InternetReadFile(hUrl, buffer, sizeof(buffer), &bytesRead) && bytesRead > 0)
        {
            out.write(buffer, bytesRead);
            hasData = true;
        }

        out.close();
        InternetCloseHandle(hUrl);
        InternetCloseHandle(hInternet);
        return hasData;
    }

    // Побайтовое сравнение текущего .exe со скачанным файлом (защита от цикла перезапусков)
    inline bool areFilesIdentical(const std::string &pathA, const std::string &pathB)
    {
        std::ifstream f1(pathA, std::ios::binary | std::ios::ate);
        std::ifstream f2(pathB, std::ios::binary | std::ios::ate);
        if (!f1.is_open() || !f2.is_open())
            return false;

        std::streamsize size1 = f1.tellg();
        std::streamsize size2 = f2.tellg();
        if (size1 != size2 || size1 <= 0)
            return false;

        f1.seekg(0, std::ios::beg);
        f2.seekg(0, std::ios::beg);

        const size_t chunkSize = 65536;
        std::vector<char> buf1(chunkSize), buf2(chunkSize);

        while (f1 && f2)
        {
            f1.read(buf1.data(), chunkSize);
            f2.read(buf2.data(), chunkSize);
            std::streamsize r1 = f1.gcount();
            std::streamsize r2 = f2.gcount();
            if (r1 != r2)
                return false;
            if (!std::equal(buf1.begin(), buf1.begin() + r1, buf2.begin()))
                return false;
        }
        return true;
    }

    inline std::string trim(const std::string &s)
    {
        size_t start = s.find_first_not_of(" \r\n\t");
        if (start == std::string::npos)
            return "";
        size_t end = s.find_last_not_of(" \r\n\t");
        return s.substr(start, end - start + 1);
    }

    // Возвращает true, только если remote строго больше local (например, 2.2 > 2.1 или 2.10 > 2.2)
    inline bool isVersionNewer(const std::string &remote, const std::string &local)
    {
        size_t i = 0, j = 0;
        while (i < remote.size() || j < local.size())
        {
            int numR = 0, numL = 0;
            while (i < remote.size() && isdigit((unsigned char)remote[i]))
                numR = numR * 10 + (remote[i++] - '0');
            while (j < local.size() && isdigit((unsigned char)local[j]))
                numL = numL * 10 + (local[j++] - '0');

            if (numR > numL)
                return true;
            if (numR < numL)
                return false;

            if (i < remote.size() && remote[i] == '.')
                i++;
            if (j < local.size() && local[j] == '.')
                j++;
            if ((i < remote.size() && !isdigit((unsigned char)remote[i])) ||
                (j < local.size() && !isdigit((unsigned char)local[j])))
                break;
        }
        return false;
    }

    // silent == true при фоновой проверке на старте, false — при ручном нажатии в меню
    inline bool checkAndInstallUpdate(bool silent)
    {
        if (silent && !autoUpdate)
            return false;

        std::string remoteVer = trim(downloadString(GITHUB_RAW_BASE + "/version.txt"));
        if (remoteVer.empty())
        {
            if (!silent)
                MessageBoxA(NULL, "Не удалось проверить обновления. Проверьте подключение к интернету.", "Desktop Cats", MB_OK | MB_ICONWARNING);
            return false;
        }

        if (!isVersionNewer(remoteVer, CURRENT_VERSION))
        {
            if (!silent)
                MessageBoxA(NULL, ("У вас установлена актуальная версия (" + CURRENT_VERSION + ").").c_str(), "Desktop Cats", MB_OK | MB_ICONINFORMATION);
            return false;
        }

        if (!silent)
        {
            std::string ask = "Доступна новая версия: " + remoteVer + " (текущая: " + CURRENT_VERSION + ").\nОбновить программу сейчас?";
            if (MessageBoxA(NULL, ask.c_str(), "Обновление Desktop Cats", MB_YESNO | MB_ICONQUESTION) != IDYES)
                return false;
        }

        std::string tmpExe = "update_tmp.exe";
        // Сначала пробуем скачать DesktopCats.exe, при неудаче — резервный main.exe
        bool downloaded = downloadFile(GITHUB_RAW_BASE + "/DesktopCats.exe", tmpExe);
        if (!downloaded)
        {
            DeleteFileA(tmpExe.c_str());
            downloaded = downloadFile(GITHUB_RAW_BASE + "/main.exe", tmpExe);
        }

        if (!downloaded)
        {
            DeleteFileA(tmpExe.c_str());
            if (!silent)
                MessageBoxA(NULL, "Не удалось скачать файл обновления.", "Desktop Cats", MB_OK | MB_ICONERROR);
            return false;
        }

        char currentExePath[MAX_PATH];
        GetModuleFileNameA(NULL, currentExePath, MAX_PATH);
        std::string currentExeStr(currentExePath);

        // Защита от бесконечного цикла, если version.txt обновили, а main.exe на сервере ещё старый
        if (areFilesIdentical(currentExeStr, tmpExe))
        {
            DeleteFileA(tmpExe.c_str());
            if (!silent)
                MessageBoxA(NULL, "Скачанный файл идентичен текущей версии. Перезапуск отменён.", "Desktop Cats", MB_OK | MB_ICONINFORMATION);
            return false;
        }

        std::string exeName = currentExeStr.substr(currentExeStr.find_last_of("\\/") + 1);

        std::ofstream bat("update.bat");
        if (!bat.is_open())
        {
            DeleteFileA(tmpExe.c_str());
            return false;
        }

        bat << "@echo off\r\n"
            << "cd /d \"%~dp0\"\r\n"
            << "timeout /t 1 /nobreak > nul\r\n"
            << ":loop\r\n"
            << "del /f /q \"" << exeName << "\" > nul 2>&1\r\n"
            << "if exist \"" << exeName << "\" (\r\n"
            << "    timeout /t 1 /nobreak > nul\r\n"
            << "    goto loop\r\n"
            << ")\r\n"
            << ":moveloop\r\n"
            << "move /y \"" << tmpExe << "\" \"" << exeName << "\" > nul 2>&1\r\n"
            << "if not exist \"" << exeName << "\" (\r\n"
            << "    timeout /t 1 /nobreak > nul\r\n"
            << "    goto moveloop\r\n"
            << ")\r\n"
            << "timeout /t 2 /nobreak > nul\r\n"
            << "start \"\" \"%~dp0" << exeName << "\" --updated\r\n"
            << "del \"%~f0\"\r\n";
        bat.close();

        ShellExecuteA(NULL, "open", "update.bat", NULL, NULL, SW_HIDE);
        return true;
    }
}