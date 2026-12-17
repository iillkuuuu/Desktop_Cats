#pragma once
#include <windows.h>
#include <wininet.h>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <algorithm>

const std::string GITHUB_RAW_BASE = "https://raw.githubusercontent.com/iillkuuuu/cats/main/app/";
const std::string CURRENT_VERSION = "1.2";

namespace AppSystem
{

    // Скачивает текст по URL напрямую без кэша Windows и проверяет HTTP 200
    inline bool downloadTextNoCache(const std::string &url, std::string &outData)
    {
        outData.clear();
        HINTERNET hInet = InternetOpenA("DesktopCatsUpdater/1.1", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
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

    // Скачивает бинарный файл (.exe) по URL напрямую без кэша
    inline bool downloadFileNoCache(const std::string &url, const std::string &savePath)
    {
        HINTERNET hInet = InternetOpenA("DesktopCatsUpdater/1.1", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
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
        DWORD bytesRead = 0;
        DWORD totalBytes = 0;
        while (InternetReadFile(hUrl, buf, sizeof(buf), &bytesRead) && bytesRead > 0)
        {
            out.write(buf, bytesRead);
            totalBytes += bytesRead;
        }
        out.close();

        InternetCloseHandle(hUrl);
        InternetCloseHandle(hInet);
        return totalBytes > 10000; // Защита от скачивания пустого или битого файла
    }

    inline std::string cleanVersionString(std::string ver)
    {
        // Оставляем только цифры и точки (убирает BOM, пробелы, UTF-16 нули и букву v)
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

        std::string rawVer;
        if (!downloadTextNoCache(GITHUB_RAW_BASE + "version.txt", rawVer))
        {
            if (!silent)
                MessageBoxW(NULL, L"Не удалось получить version.txt с GitHub (проверьте интернет или наличие файла в папке app/).", L"Desktop Cats", MB_ICONWARNING);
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
                MessageBoxW(NULL, L"Ошибка загрузки новой версии main.exe из папки app/.", L"Desktop Cats", MB_ICONERROR);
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
