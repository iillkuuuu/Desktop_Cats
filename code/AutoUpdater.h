#pragma once
#include <windows.h>
#include <wininet.h>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <algorithm>

const std::string GITHUB_RAW_BASE = "https://raw.githubusercontent.com/iillkuuuu/Desktop_Cats/main/app/";
const std::string CURRENT_VERSION = "2.0";

namespace AppSystem
{

    inline bool downloadTextNoCache(const std::string &url, std::string &outData)
    {
        outData.clear();
        HINTERNET hInet = InternetOpenA("DesktopCatsUpdater/1.7", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
        if (!hInet)
            return false;

        DWORD flags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_PRAGMA_NOCACHE | INTERNET_FLAG_SECURE;
        HINTERNET hUrl = InternetOpenUrlA(hInet, url.c_str(), NULL, 0, flags, 0);
        if (!hUrl)
        {
            InternetCloseHandle(hInet);
            return false;
        }

        DWORD statusCode = 0, statusSize = sizeof(statusCode);
        HttpQueryInfoA(hUrl, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &statusCode, &statusSize, NULL);
        if (statusCode != 200)
        {
            InternetCloseHandle(hUrl);
            InternetCloseHandle(hInet);
            return false;
        }

        char buf[1024];
        DWORD bytesRead = 0;
        while (InternetReadFile(hUrl, buf, sizeof(buf), &bytesRead) && bytesRead > 0)
        {
            outData.append(buf, bytesRead);
        }

        InternetCloseHandle(hUrl);
        InternetCloseHandle(hInet);
        return !outData.empty();
    }

    inline bool downloadFileNoCache(const std::string &url, const std::string &savePath)
    {
        HINTERNET hInet = InternetOpenA("DesktopCatsUpdater/1.7", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
        if (!hInet)
            return false;

        DWORD flags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_PRAGMA_NOCACHE | INTERNET_FLAG_SECURE;
        HINTERNET hUrl = InternetOpenUrlA(hInet, url.c_str(), NULL, 0, flags, 0);
        if (!hUrl)
        {
            InternetCloseHandle(hInet);
            return false;
        }

        DWORD statusCode = 0, statusSize = sizeof(statusCode);
        HttpQueryInfoA(hUrl, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &statusCode, &statusSize, NULL);
        if (statusCode != 200)
        {
            InternetCloseHandle(hUrl);
            InternetCloseHandle(hInet);
            return false;
        }

        std::ofstream out(savePath, std::ios::binary);
        if (!out.is_open())
        {
            InternetCloseHandle(hUrl);
            InternetCloseHandle(hInet);
            return false;
        }

        char buf[8192];
        DWORD bytesRead = 0, totalBytes = 0;
        while (InternetReadFile(hUrl, buf, sizeof(buf), &bytesRead) && bytesRead > 0)
        {
            out.write(buf, bytesRead);
            totalBytes += bytesRead;
        }
        out.close();

        InternetCloseHandle(hUrl);
        InternetCloseHandle(hInet);
        return totalBytes > 10000;
    }

    inline std::string cleanVersionString(std::string ver)
    {
        ver.erase(std::remove_if(ver.begin(), ver.end(), [](unsigned char c)
                                 { return !(c >= '0' && c <= '9') && c != '.'; }),
                  ver.end());
        return ver;
    }

    inline std::vector<int> parseVersion(const std::string &ver)
    {
        std::vector<int> parts;
        std::stringstream ss(cleanVersionString(ver));
        std::string item;
        while (std::getline(ss, item, '.'))
        {
            parts.push_back(item.empty() ? 0 : std::stoi(item));
        }
        return parts;
    }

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
        return false;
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
                exists = true;
            RegCloseKey(hKey);
        }
        return exists;
    }

    inline bool checkAndInstallUpdate(bool silent = true)
    {
        std::remove("update_tmp.exe");
        std::remove("update.bat");
        std::remove("update.vbs");

        std::string rawVer;
        if (!downloadTextNoCache(GITHUB_RAW_BASE + "version.txt", rawVer))
        {
            if (!silent)
                MessageBoxW(NULL, L"Не удалось получить version.txt с GitHub.", L"Desktop Cats", MB_ICONWARNING);
            return false;
        }

        std::string cleanRemote = cleanVersionString(rawVer);
        if (!isNewerVersion(cleanRemote, CURRENT_VERSION))
        {
            if (!silent)
            {
                std::wstring wCur(CURRENT_VERSION.begin(), CURRENT_VERSION.end());
                std::wstring wRem(cleanRemote.begin(), cleanRemote.end());
                std::wstring msg = L"Обновлений нет.\nВаша версия: " + wCur + L"\nВерсия на GitHub: " + (wRem.empty() ? L"пусто" : wRem);
                MessageBoxW(NULL, msg.c_str(), L"Desktop Cats", MB_ICONINFORMATION);
            }
            return false;
        }

        std::string newExeFile = "update_tmp.exe";
        if (!downloadFileNoCache(GITHUB_RAW_BASE + "main.exe", newExeFile))
        {
            if (!silent)
                MessageBoxW(NULL, L"Ошибка загрузки новой версии main.exe.", L"Desktop Cats", MB_ICONERROR);
            return false;
        }

        char curExePath[MAX_PATH];
        GetModuleFileNameA(NULL, curExePath, MAX_PATH);
        std::string curExe(curExePath);

        size_t lastSlash = curExe.find_last_of("\\/");
        std::string exeName = (lastSlash != std::string::npos) ? curExe.substr(lastSlash + 1) : "main.exe";

        std::ofstream bat("update.bat");
        if (bat.is_open())
        {
            bat << "@echo off\r\n"
                << "cd /d \"%~dp0\"\r\n"
                << "ping -n 3 127.0.0.1 >nul\r\n"
                << "set /a tries=0\r\n"
                << ":loop\r\n"
                << "set /a tries+=1\r\n"
                << "move /y \"" << newExeFile << "\" \"" << exeName << "\" >nul 2>&1\r\n"
                << "if exist \"" << newExeFile << "\" (\r\n"
                << "    if %tries% lss 20 (\r\n"
                << "        ping -n 2 127.0.0.1 >nul\r\n"
                << "        goto loop\r\n"
                << "    )\r\n"
                << ")\r\n"
                << "start \"\" \"" << exeName << "\"\r\n"
                << "del \"update.vbs\" >nul 2>&1\r\n"
                << "del \"%~f0\"\r\n";
            bat.close();
        }

        // Обёртка VBScript запускает update.bat с флагом 0 (полностью скрыто, без окна)
        std::ofstream vbs("update.vbs");
        if (vbs.is_open())
        {
            vbs << "Set WshShell = CreateObject(\"WScript.Shell\")\r\n"
                << "WshShell.Run \"\"\"update.bat\"\"\", 0, False\r\n";
            vbs.close();
        }

        STARTUPINFOA si = {sizeof(STARTUPINFOA)};
        PROCESS_INFORMATION pi = {};

        if (CreateProcessA(NULL, (LPSTR) "wscript.exe update.vbs", NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
        {
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            return true;
        }

        return false;
    }
}