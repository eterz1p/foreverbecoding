#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <psapi.h>
#include <commctrl.h>

#include <stdio.h>
#include <stdbool.h>
#include "elog.h"

#define QUICK_LOG(msg) do {fprintf(stdout, "%s", (msg));} while (0)

// WTF WINDOW // for TaskBoxes??
#pragma comment(linker, "\"/manifestdependency:type='win32' \
name='Microsoft.Windows.Common-Controls' version='6.0.0.0' \
processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

// NOTES:
// yiw => yank a word!
// ReadProcessMemory => check this out!;

///// Right way.
// if (SomeFunctionThatReturnsBoolean()) 
// { 
// }
// // or
// if (SomeFunctionThatReturnsBoolean() != FALSE)
// { 
// }
// if (result == TRUE) // Wrong!
// {
//     ... 
// }

#define GAME_TITLE (LPCWSTR)L"Basement"

void DisplayGoodFuckingBye(void)
{
    MessageBoxW(
        NULL,
        (LPCWSTR)L"TO WYPIERDALAJ!",
        (LPCWSTR)L"WON!",
        MB_ICONEXCLAMATION
    );
}

int DisplayWelcomeQuestion(void)
{
    return MessageBoxW(
        NULL,
        (LPCWSTR)L"Czy chcesz rozpoczac gre?",
        (LPCWSTR)L"Witaj",
        MB_ICONINFORMATION | MB_YESNO
    );
}



int main(int argc, char* argv[])
{
    HINSTANCE instance = GetModuleHandle(NULL);

    char buffer[MAX_PATH];
    DWORD numwc = GetModuleFileNameA(instance, buffer, MAX_PATH);

    HANDLE process = GetCurrentProcess();
    MODULEINFO module_info;
    if (GetModuleInformation(process, instance, &module_info, sizeof(module_info)) == 0) {
        elog_abort("grubo");
    }

    //TaskDialogIndirect();


// PROCESSOR_ARCHITECTURE_AMD64
// PROCESSOR_ARCHITECTURE_ARM
// PROCESSOR_ARCHITECTURE_ARM64
// PROCESSOR_ARCHITECTURE_IA64
// PROCESSOR_ARCHITECTURE_INTEL
// PROCESSOR_ARCHITECTURE_UNKNOWN

    SYSTEM_INFO sys_info;
    GetSystemInfo(&sys_info);

    switch (sys_info.wProcessorArchitecture)
    {
        case PROCESSOR_ARCHITECTURE_INTEL: elog_s("INTEL"); break;
        case PROCESSOR_ARCHITECTURE_AMD64: elog_s("AMD"); break;
        case PROCESSOR_ARCHITECTURE_ARM64: elog_s("ARM"); break;
        case PROCESSOR_ARCHITECTURE_IA64: elog_s("IA"); break;
        default: elog_s("DEF");
    }
    


    elog_abort("TEST_END");

    int msgboxID = DisplayWelcomeQuestion(); 
    if (msgboxID == IDNO) {
        DisplayGoodFuckingBye();
        return 0;
    }
    else
    {
        // TaskDialog(
        //     NULL,
            
        // );        
    } 
    
    // switch (msgboxID)
    // {
    //     case IDABORT:    printf("IDABORT");    break;
    //     case IDCANCEL:   printf("IDCANCEL");   break;
    //     case IDCONTINUE: printf("IDCONTINUE"); break;
    //     case IDIGNORE:   printf("IDIGNORE");   break;
    //     case IDNO:       printf("IDNO");       break;
    //     case IDOK:       printf("IDOK");       break;
    //     case IDRETRY:    printf("IDRETRY");    break;
    //     case IDTRYAGAIN: printf("IDTRYAGAIN"); break;
    //     case IDYES:      printf("IDYES");      break;
    // }
}

bool create_directory_win32_utf8(const char* path)
{
    wchar_t wbuffer[MAX_PATH];
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, wbuffer, MAX_PATH) == 0) {
        return false;
    }
    if (CreateDirectoryW(wbuffer, NULL) == 0) {
        DWORD err = GetLastError();
        if (err == ERROR_ALREADY_EXISTS) {
             return true;
        }
        return false;
    }
    return true;
}

int DisplayWelcomeBox()
{
    int msgboxID = MessageBoxW(
        NULL,
        (LPCWSTR)L"",
        (LPCWSTR)L"",
        MB_ICONWARNING | MB_CANCELTRYCONTINUE | MB_DEFBUTTON2
    );
}

int DisplayResourceNAMessageBox()
{
    int msgboxID = MessageBoxW(
        NULL,
        (LPCWSTR)L"Resource not available\nDo you want to try again?",
        (LPCWSTR)L"Account Details",
        MB_ICONWARNING | MB_CANCELTRYCONTINUE | MB_DEFBUTTON2
    );

    switch (msgboxID)
    {
    case IDCANCEL:
        // TODO: add code
        break;
    case IDTRYAGAIN:
        // TODO: add code
        break;
    case IDCONTINUE:
        // TODO: add code
        break;
    }

    return msgboxID;
}

#if 0 
bool create_directory_win32_utf8(const char* path);
int DisplayResourceNAMessageBox();

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    QUICK_LOG("=== Welcome to WinApi Showcase! ===");

    char cwdbuf[MAX_PATH];
    if (GetCurrentDirectoryA(sizeof(cwdbuf), cwdbuf) != 0) {
        fprintf(stdout, " (cwd: %s)\n\n", cwdbuf);
    }

    QUICK_LOG("[Create File Showcase]\n");
    const char* filename = "winapi_testfile.txt";
    HANDLE hFile = CreateFileA(filename,
                              GENERIC_READ | GENERIC_WRITE,
                              0,
                              NULL,
                              OPEN_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL,
                              NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        char buffer[256] = {0};

        FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        err,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        buffer,
        sizeof(buffer), NULL);

        fprintf(stdout, "\tFailed to create file: %s. Error: %s\n", filename, buffer);
    }
    else
    {
        fprintf(stdout, "\tCreate File function was succesfull\n");
        DWORD err = GetLastError();
        if (err == ERROR_ALREADY_EXISTS) {    
            fprintf(stdout, "\tFile named '%s' already exists!\n", filename);
        }
        else
        {
            fprintf(stdout, "\tSuccesfuly created file: %s\n", filename);
        }

        const char* write_me = "Im a little sleepy now.";
        DWORD bytes = 0;
        if (WriteFile(hFile, (LPCVOID)write_me, (DWORD)strlen(write_me), &bytes, NULL) == FALSE) {
            printf("\tWriting to a file '%s' failed!\n", filename);
        }
        else
        {
            printf("\tWriting to a file '%s' succeeded!\n"
                   "\tBytes written: %d\n",
                    filename, bytes);
        }
        CloseHandle(hFile);
        QUICK_LOG("[TEST WITH FILEHANDLING END.]\n");
    } /* FILE CREATE END. */

    {
        QUICK_LOG("[CONVERT UTF-8 TO UTF-16 WINDOWS FUCKERY]\n");
        const char* string_to_convert = "Bangaranggg";
        wchar_t wbuffer[256];
        if (MultiByteToWideChar(CP_UTF8, 0, string_to_convert, -1, wbuffer, sizeof(wbuffer)/sizeof(wchar_t)) == 0) {
            printf("\tFAIL: utf-8 string '%s' to utf-16\n", string_to_convert);            
        }
        else
        {
            printf("\tSUCCESS: utf-8 string '%s' to utf-16\n", string_to_convert);            
        }
        QUICK_LOG("[TEST CONVERTION CHAR TO WCHAR_T END]\n");
    }

    {
        QUICK_LOG("[CREATE DIRECTORY TEST]\n");
        const char* path = "FOLDER"; // created relative to cwd.
        if (!create_directory_win32_utf8(path)) {
            printf("\tFailed to create directory!\n");
        }  
        else
        {
            printf("\tDirectory succesfuly created!\n");
        }
    }


    return 0;
}
#endif

