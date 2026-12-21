#include "logging.h"
#include <stdarg.h>
#include <stdio.h>
#include <windows.h>
#include <wchar.h>

static const wchar_t* LogFilePath()
{
    static wchar_t path[MAX_PATH];
    static bool initialized = false;
    if (!initialized)
    {
        initialized = true;
        if (!GetModuleFileNameW(0, path, MAX_PATH))
        {
            wcscpy_s(path, MAX_PATH, L"PurblePlace.log");
            return path;
        }
        wchar_t* extension = wcsrchr(path, L'.');
        wchar_t* separator = wcsrchr(path, L'\\');
        if (extension && (!separator || extension > separator) && MAX_PATH - (extension - path) > 5)
            wcscpy_s(extension, MAX_PATH - (extension - path), L".log");
        else
            wcscat_s(path, MAX_PATH, L".log");
    }
    return path;
}

static void WriteLog(const wchar_t* format, va_list args)
{
    FILE* file = 0;
    if (_wfopen_s(&file, LogFilePath(), L"a, ccs=UTF-8") != 0)
        return;
    vfwprintf(file, format, args);
    fputwc(L'\n', file);
    fclose(file);
}

void __cdecl Log(unsigned int level, const wchar_t* format, ...)
{
    (void)level;
    va_list args;
    va_start(args, format);
    WriteLog(format, args);
    va_end(args);
}

void __cdecl Log(const wchar_t* context, const wchar_t* format, ...)
{
    va_list args;
    va_start(args, format);
    WriteLog(context, args);
    va_end(args);
}

void __stdcall RegisterLogNameResolver(LogNameResolver resolver)
{
    (void)resolver;
}
