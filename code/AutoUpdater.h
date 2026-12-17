#pragma once
#include <windows.h>
#include <urlmon.h>
#include <wininet.h>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <algorithm>

// Впишите сюда прямую RAW-ссылку на папку вашего репозитория на GitHub:
const std::string GITHUB_RAW_BASE = "https://raw.githubusercontent.com/iillkuuuu/cats/main/app/";
const std::string CURRENT_VERSION = "1.1";

namespace AppSystem
{

    // Разбивает строку версии ("v1.2.10") на числа [1, 2, 10]
    inline std::vector<int> parseVersion(std::string ver)
    {
        std::vector<int> parts;
        // Убираем BOM, пробелы, переносы строк и префикс 'v'/'V'
        ver.erase(std::remove_if(ver.begin(), ver.end(), [](unsigned char c)
                                 { return c == '\r' || c == '\n' || c == ' ' || c == '\t' || c == 'v' || c == 'V' || c > 127; }),
                  ver.end());

        std::stringstream ss(ver);
        std::string item;
        while (std::getline(ss, item, '.'))
        {
            try
            {
                parts.push_back(item.empty() ? 0 : std::stoi(item));
            }
            catch (...)
            {
                parts.push_back(0);
            }
        }
        return parts;
    }

    // Возвращает true ТОЛЬКО если remote строго больше local
    inline bool isNewerVersion(const std::string &remote, const std::string &local)
    {
        std::vector<int> r = parseVersion(remote);
        std::vector<int> l = parseVersion(local);
        if (r.empty())
            return false;

        size_t maxLen = std::max(r.size(), l.size());
        r.resize(maxLen, 0);
        l.resize(maxLen, 0);

        for (size_t i = 0; i < maxLen; ++i)
        {
            if (r[i] > l[i])
                return true;
            if (r[i] < l[i])
                return false;
        }
        return false; // Версии равны
    }

    inline void setAutoStart(bool enable)
    {
        HKEY hKey;
        const char *runPath = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        const char *appName = "DesktopCatsOverlay";

        if (RegOpenKeyExA(HKEY_CURRENT_USER, runPath, 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS)
        {
            if (enable)
            {
                char exePath[MAX_PATH];
                GetModuleFileNameA(NULL, exePath, MAX_PATH);
                std::string quotedPath = "\"" + std::string(exePath) + "\"";
                RegSetValueExA(hKey, appName, 0, REG_SZ, (const BYTE *)quotedPath.c_str(), (DWORD)(quotedPath.size() + 1));
            }
            else
            {
                RegDeleteValueA(hKey, appName);
            }
            RegCloseKey(hKey);
        }
    }

    inline bool isAutoStartEnabled()
    {
        HKEY hKey;
        const char *runPath = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        const char *appName = "DesktopCatsOverlay";
        bool exists = false;

        if (RegOpenKeyExA(HKEY_CURRENT_USER, runPath, 0, KEY_QUERY_VALUE, &hKey) == ERROR_SUCCESS)
        {
            if (RegQueryValueExA(hKey, appName, NULL, NULL, NULL, NULL) == ERROR_SUCCESS)
            {
                exists = true;
            }
            RegCloseKey(hKey);
        }
        return exists;
    }

    inline bool checkAndInstallUpdate(bool silent = true)
    {
        std::remove("update_tmp.exe"); // Удаляем хвосты от прошлых неудачных попыток

        std::string tick = std::to_string(GetTickCount());
        std::string verUrl = GITHUB_RAW_BASE + "version.txt?t=" + tick;
        std::string tmpVerFile = "remote_ver.tmp";

        DeleteUrlCacheEntryA(verUrl.c_str());
        if (URLDownloadToFileA(NULL, verUrl.c_str(), tmpVerFile.c_str(), 0, NULL) != S_OK)
        {
            if (!silent)
                MessageBoxA(NULL, "Не удалось подключиться к GitHub.", "Desktop Cats", MB_ICONWARNING);
            return false;
        }

        std::string remoteVer;
        std::ifstream in(tmpVerFile);
        if (in.is_open())
        {
            std::getline(in, remoteVer);
            in.close();
        }
        std::remove(tmpVerFile.c_str());

        // Обновляем ТОЛЬКО если версия на GitHub строго выше локальной
        if (!isNewerVersion(remoteVer, CURRENT_VERSION))
        {
            if (!silent)
            {
                MessageBoxA(NULL, ("Обновлений нет. У вас актуальная версия (" + CURRENT_VERSION + ").").c_str(), "Desktop Cats", MB_ICONINFORMATION);
            }
            return false;
        }

        std::string exeUrl = GITHUB_RAW_BASE + "main.exe?t=" + tick;
        std::string newExeFile = "update_tmp.exe";

        DeleteUrlCacheEntryA(exeUrl.c_str());
        if (URLDownloadToFileA(NULL, exeUrl.c_str(), newExeFile.c_str(), 0, NULL) != S_OK)
        {
            if (!silent)
                MessageBoxA(NULL, "Ошибка загрузки новой версии main.exe.", "Desktop Cats", MB_ICONERROR);
            return false;
        }

        char curExePath[MAX_PATH];
        GetModuleFileNameA(NULL, curExePath, MAX_PATH);
        std::string curExe(curExePath);

        size_t lastSlash = curExe.find_last_of("\\/");
        std::string exeDir = (lastSlash != std::string::npos) ? curExe.substr(0, lastSlash) : ".";
        std::string exeName = (lastSlash != std::string::npos) ? curExe.substr(lastSlash + 1) : "main.exe";

        std::string cmd = "cmd.exe /c \"cd /d \"" + exeDir + "\" && for /L %i in (1,1,10) do (if exist \"" + newExeFile + "\" (move /y \"" + newExeFile + "\" \"" + exeName + "\" >nul 2>&1 || timeout /t 1 /nobreak >nul)) && start \"\" \"" + exeName + "\"\"";

        STARTUPINFOA si = {sizeof(STARTUPINFOA)};
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        PROCESS_INFORMATION pi = {};

        if (CreateProcessA(NULL, (LPSTR)cmd.c_str(), NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi))
        {
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            return true;
        }

        return false;
    }
}