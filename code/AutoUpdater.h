#pragma once
#include <windows.h>
#include <urlmon.h>
#include <wininet.h>
#include <string>
#include <fstream>
#include <cstdio>

// Впишите сюда прямую RAW-ссылку на папку вашего репозитория на GitHub:
const std::string GITHUB_RAW_BASE = "https://raw.githubusercontent.com/iillkuuuu/cats/main/app/";
const std::string CURRENT_VERSION = "1.0";

namespace AppSystem
{

    // Включить или выключить автозапуск вместе с Windows (через реестр текущего пользователя)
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

    // Проверка, включён ли сейчас автозапуск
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

    // Проверка и установка обновления с GitHub Raw (возвращает true, если начат перезапуск)
    inline bool checkAndInstallUpdate(bool silent = true)
    {
        // Добавляем случайный параметр ?t=..., чтобы Windows не брала старый файл из кэша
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

        // Убираем лишние пробелы и переносы строк
        while (!remoteVer.empty() && (remoteVer.back() == '\r' || remoteVer.back() == '\n' || remoteVer.back() == ' '))
        {
            remoteVer.pop_back();
        }

        if (remoteVer.empty() || remoteVer == CURRENT_VERSION)
        {
            if (!silent)
                MessageBoxA(NULL, ("У вас актуальная версия (" + CURRENT_VERSION + ").").c_str(), "Desktop Cats", MB_ICONINFORMATION);
            return false;
        }

        // Скачиваем новый exe-файл из репозитория
        std::string exeUrl = GITHUB_RAW_BASE + "main.exe?t=" + tick;
        std::string newExeFile = "update_tmp.exe";

        DeleteUrlCacheEntryA(exeUrl.c_str());
        if (URLDownloadToFileA(NULL, exeUrl.c_str(), newExeFile.c_str(), 0, NULL) != S_OK)
        {
            if (!silent)
                MessageBoxA(NULL, "Ошибка загрузки новой версии main.exe.", "Desktop Cats", MB_ICONERROR);
            return false;
        }

        // Получаем путь текущего exe и запускаем тихую подмену с перезапуском
        char curExePath[MAX_PATH];
        GetModuleFileNameA(NULL, curExePath, MAX_PATH);
        std::string curExe(curExePath);

        // Меняем рабочую папку на папку с exe, чтобы автозапуск из System32 не терял файлы
        size_t lastSlash = curExe.find_last_of("\\/");
        std::string exeDir = (lastSlash != std::string::npos) ? curExe.substr(0, lastSlash) : ".";
        std::string exeName = (lastSlash != std::string::npos) ? curExe.substr(lastSlash + 1) : "main.exe";

        std::string cmd = "cmd.exe /c \"cd /d \"" + exeDir + "\" && timeout /t 1 /nobreak >nul && move /y \"" + newExeFile + "\" \"" + exeName + "\" && start \"\" \"" + exeName + "\"\"";

        STARTUPINFOA si = {sizeof(STARTUPINFOA)};
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        PROCESS_INFORMATION pi = {};

        if (CreateProcessA(NULL, (LPSTR)cmd.c_str(), NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi))
        {
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            return true; // Сигнал программе немедленно закрыться для завершения обновления
        }

        return false;
    }
}
