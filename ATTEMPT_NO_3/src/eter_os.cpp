// eter_engine_os.cpp
//#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <stdio.h>

#include "base/base_types.h"
#include "base/base_memory.h"
#include "base/base_str.h"
#include "elog.h"

#define SYS_PATH_ABSOLUTE_MAX (2048)

// bool_u32 sys_get_absolute_program_path(char* buffer, uint32_t buffer_size)
// {
//     DWORD len = GetModuleFileNameA(NULL, buffer, buffer_size);
//     if (len == 0 || len == buffer_size)
//     {
//         return (0);
//     }
//     return (1);
// }

base_str8 sys_get_absolute_exectuable_path(ScratchBuffer* arena)
{
    assert(arena);
    base_str8 str = {0};
    char buffer[SYS_PATH_ABSOLUTE_MAX];
    DWORD len = GetModuleFileNameA(NULL, buffer, SYS_PATH_ABSOLUTE_MAX);
    if (len == 0 || len == SYS_PATH_ABSOLUTE_MAX)
    {
        return str;
    }
    uint8_t* memory = scratch_buffer_bump(arena, len);
    memcpy(memory, buffer, len);
    str.mem = memory;
    str.size = len;
    return str;
}

bool_u32 sys_dir_exists(base_str8 path)
{
    
    return (1);
}

void* os_allocate_memory(uint64_t size)
{
    return VirtualAlloc(0, size, MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
}

struct debug_read_file_result
{
    uint32_t file_size;
    void* memory;
};
internal void debug_os_free_entire_file_memory(debug_read_file_result debug)
{
    if (debug.memory)
    {
        VirtualFree(debug.memory, 0, MEM_RELEASE);
    }
}
internal debug_read_file_result debug_os_read_entire_file(const char* filename)
{
    // credit: Casey Muratori
    debug_read_file_result result = {0};

    HANDLE FileHandle = CreateFileA(filename,
                                   GENERIC_READ,
                                   FILE_SHARE_READ,
                                   NULL,
                                   OPEN_EXISTING,
                                   0, 0);
    if (FileHandle != INVALID_HANDLE_VALUE)
    {
        LARGE_INTEGER file_size;
        if (GetFileSizeEx(FileHandle, &file_size))
        {
            assert(file_size.QuadPart <= 0xFFFFFFFF);
            uint32_t file_size_32 = (uint32_t)file_size.QuadPart;
            result.memory = VirtualAlloc(0, file_size.QuadPart, MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
            if (result.memory)
            {
                DWORD BytesRead;
                if (ReadFile(FileHandle, result.memory, file_size_32, &BytesRead, NULL) && 
                    (file_size_32 == BytesRead))
                {
                    result.file_size = file_size_32;
                }
                else
                {
                    debug_os_free_entire_file_memory(result);
                    result.memory = NULL;
                }
            }
        }

        CloseHandle(FileHandle);
    }

    return result;
}

uint8_t* os_read_text_file_and_null_terminate(const char* path, ScratchBuffer* transient)
{
    assert(path);
    assert(transient);

    FILE* f = fopen(path, "rb");
    if (!f)
    {
        return NULL;
    }

    // TODO(eter): Error checking 
    fseek(f, 0, SEEK_END);
    long byte_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    uint8_t* buf = (uint8_t*)scratch_buffer_bump(transient, byte_size + 1);
    if (!buf)  // arena out of memory
    {
        fclose(f);
        return NULL;
    }

    size_t bytes_read = fread(buf, 1, byte_size, f);
    fclose(f);

    if ((long)bytes_read != byte_size)
    {
        return NULL;
    }

    buf[byte_size] = '\0';
    return buf;
}

 

