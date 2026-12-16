#include "win32_debug_console.h"

#include <Windows.h>
#include <stdarg.h>
#include <stdbool.h>

#define internal    static
#define file_global static
#define MAX_DEBUG_OUTPUT (256)

file_global HANDLE g_debug_console;
file_global bool g_console_opened;

internal HANDLE win32_alloc_console(void);

bool win32_console_open(void)
{
    if (g_console_opened) {
        return false;
    }

    g_debug_console = win32_alloc_console();
    if (g_debug_console == NULL) {
        return false;
    }
    g_console_opened = true;

    return true;
}

void win32_console_close(void)
{
    if (g_console_opened) {
        HWND console_wnd = GetConsoleWindow();
        FreeConsole(); 
        PostMessage(console_wnd, WM_CLOSE, 0, 0);

        g_console_opened = false;
        g_debug_console = NULL;
    }
}

void win32_console_write(const char* fmt, ... )
{
    if (!g_console_opened) {
        return;
    }

    char buffer[MAX_DEBUG_OUTPUT];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer,sizeof(buffer),fmt,args);
    va_end(args);

    WriteConsoleA(g_debug_console, buffer, (DWORD)strlen(buffer), NULL, NULL);
}

internal HANDLE win32_alloc_console(void)
{
    BOOL ret;
    HANDLE h = NULL;
    ret = AllocConsole();
    if (ret != 0) 
    {
        h = GetStdHandle(STD_ERROR_HANDLE);
        if (h == INVALID_HANDLE_VALUE) {
            FreeConsole();
            h = NULL;
            return h;
        }
        else // <= can also be null.
        {
            return h;
        }
    }
    else
    {
        return h;
    }
}
