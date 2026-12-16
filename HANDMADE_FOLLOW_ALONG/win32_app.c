/**
 * Follow along with handmade hero.
 * Eter loves Casey Muratori <3.
 */

/**
 * “If you don’t know how compilers work,
 *  then you don’t know how computers work.
 *  If you’re not 100% sure whether you know how compilers work,
 *  then you don’t know how they work.” - Steve Yegge
 */ 

#include <Windows.h>
#include <Xinput.h>
#include <dsound.h>
#include "win32_debug_console.h"

#include "eter_input.h"
#include "base_raw.h"
#include "base_dep.h"

#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <math.h>

#define POPUP_WARNING(msg) do { MessageBoxA(NULL, (msg), "Error", MB_OK|MB_ICONWARNING); } while (0)
#define FASTLOG(msg) win32_console_write((msg))

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} vec3_f32;

typedef struct {
    BITMAPINFO info;
    void*      memory;
    int        width;
    int        height;
    int        bytes_per_pixel;
} win32_offscreen_buffer;

global bool running;
global HWND window;

global win32_offscreen_buffer Backbuffer;

// window procedure
LRESULT CALLBACK WindowProc(HWND hwnd, UINT Msg, WPARAM wParam, LPARAM lParam);
internal void win32_translate_input(WPARAM wParam, LPARAM lParam);


typedef DWORD WINAPI x_input_get_state(DWORD dwUserIndex, XINPUT_STATE* pState);
typedef DWORD WINAPI x_input_set_state(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration);
DWORD WINAPI x_input_set_state_stub(DWORD dwUserIndex, XINPUT_VIBRATION* pVibration)
{
    return (ERROR_DEVICE_NOT_CONNECTED);
}
DWORD WINAPI x_input_get_state_stub(DWORD dwUserIndex, XINPUT_STATE* pState)
{
    return (ERROR_DEVICE_NOT_CONNECTED);
}
global x_input_get_state *XInputGetState_ = x_input_get_state_stub;
global x_input_set_state *XInputSetState_ = x_input_set_state_stub;
#define XInputGetState XInputGetState_
#define XInputSetState XInputSetState_

typedef HRESULT WINAPI direct_sound_create(LPCGUID pcGuidDevice, LPDIRECTSOUND *ppDS, LPUNKNOWN pUnkOuter);
HRESULT WINAPI direct_sound_create_stub(LPCGUID pcGuidDevice, LPDIRECTSOUND *ppDS, LPUNKNOWN pUnkOuter)
{
    return (0);
}
global direct_sound_create *DirectSoundCreate_ = direct_sound_create_stub;
#define MyDirectSoundCreate DirectSoundCreate_


typedef struct {
    int width;
    int height;
} win32_wnd_dims;
internal win32_wnd_dims win32_get_window_dimensions(HWND window)
{
    win32_wnd_dims result;

    RECT client_rect;
    GetClientRect(window, &client_rect);
    result.width = client_rect.right - client_rect.left;
    result.height = client_rect.bottom - client_rect.top;

    return result;
}

internal void Win32InitDSound(HWND Window, u32 BufferSize, u32 SamplesPerSecond)
{
    HMODULE DSoundLib = LoadLibraryA("dsound.dll");
    if (DSoundLib)
    {
        MyDirectSoundCreate = (direct_sound_create*)GetProcAddress(DSoundLib, "DirectSoundCreate");
        LPDIRECTSOUND dsound;
        if (MyDirectSoundCreate && SUCCEEDED(MyDirectSoundCreate(0, &dsound, 0)))
        {
            u16 bits_per_sample = 16;
            WAVEFORMATEX WaveFormat = {0};
            WaveFormat.wFormatTag = WAVE_FORMAT_PCM;
            WaveFormat.nChannels = 2;
            WaveFormat.nSamplesPerSec = SamplesPerSecond;
            WaveFormat.nBlockAlign = (WaveFormat.nChannels*bits_per_sample) / 8;
            WaveFormat.nAvgBytesPerSec = WaveFormat.nSamplesPerSec*WaveFormat.nBlockAlign; 
            WaveFormat.wBitsPerSample = bits_per_sample;
            WaveFormat.cbSize = 0;

            dsound->lpVtbl->SetCooperativeLevel(dsound, Window, DSSCL_PRIORITY);

            DSBUFFERDESC ds_buffer_description = {0};
            ds_buffer_description.dwSize = sizeof(ds_buffer_description);
            ds_buffer_description.dwFlags = DSBCAPS_PRIMARYBUFFER;

            LPDIRECTSOUNDBUFFER primary_sound_buffer;
            if (SUCCEEDED(dsound->lpVtbl->CreateSoundBuffer(dsound, &ds_buffer_description, &primary_sound_buffer, NULL)))
            {
                FASTLOG("[Success]: Primary buffer created succesfuly.\n");
                if (SUCCEEDED(primary_sound_buffer->lpVtbl->SetFormat(primary_sound_buffer, &WaveFormat)))
                {
                    FASTLOG("[SUCCESS]: WaveFormatex\n");
                }
                else
                {
                    FASTLOG("[FAIL]: WaveFormatex\n");
                }
            }
            else
            {
                FASTLOG("[Success]: DSOUND, primary buffer failed to init.\n");
            }
            DSBUFFERDESC secondary_buffer_desc = {0};
            secondary_buffer_desc.dwSize= sizeof(secondary_buffer_desc);
            secondary_buffer_desc.dwFlags= 0;
            secondary_buffer_desc.dwBufferBytes= BufferSize;
            secondary_buffer_desc.lpwfxFormat= &WaveFormat; // casey??
            LPDIRECTSOUNDBUFFER secondary_sound_buffer;
            if (SUCCEEDED(dsound->lpVtbl->CreateSoundBuffer(dsound, &secondary_buffer_desc, &secondary_buffer_desc, 0)))
            {
                FASTLOG("[Success]: Secondary buffer creation!.\n");
            }
            else
            {
                FASTLOG("[Fail]: Secondary buffer creation!.\n");
            }

            FASTLOG("[Success]: DSound init.");
        }
        else
        {
            FASTLOG("[Fail]: Dsound init.\n");
        }
    }
    else
    {
        FASTLOG("[Fail]: Dsound init.\n");
    }
}

internal void
render_gradient(win32_offscreen_buffer* bitmap, int xOffset, int yOffset)
{
    u8* row_of_pixels = (u8*)bitmap->memory;
    u64 byteStride = bitmap->bytes_per_pixel*bitmap->width;

    for (int y = 0; y < bitmap->height; y++) {

        u32* pixel = (u32*)row_of_pixels;
        for (int x = 0; x < bitmap->width; x++) {
            // 0x00000000;
            // *pixel++ = (u8)(y+yOffset); // B
            // *pixel++ = (u8)(x+xOffset); // G
            // *pixel++ = 0x00;   // R
            // *pixel++ = 0x00;   // A

            u8 blue = (u8)(y+yOffset);
            u8 green = (u8)(x+xOffset);

            *pixel++ = (green << 8 | blue); 

        }
        row_of_pixels+=byteStride;
    }
}

internal inline void 
render_pixel(win32_offscreen_buffer bitmap, i32 x, i32 y, u32 color)
{
    u32* pixels = (u32*)bitmap.memory;
    pixels[y*bitmap.width+x] = color;
}

internal void
render_line(win32_offscreen_buffer bitmap, i32 x1, i32 y1, i32 x2, i32 y2, u32 color)
{
    i32 dx = x2 - x1;
    i32 dy = y2 - y1;

    if (dx == 0 && dy == 0) {
        render_pixel(bitmap, x1, y1, color);
        return;
    }

    // y = y1 + m(x - x1). point-slope form.
    if (ETER_ABS(dx) >= ETER_ABS(dy)) { // step X.
  
        int step = dx < 0 ? -1 : 1;
        int x_start = x1;
        int y_start = y1;
        float m = (float)dy/dx;
      
        for (int i = 0; i < ETER_ABS(dx); i++) {
           render_pixel(bitmap, x1, y1, color);
           x1+=step;
           y1 =y_start + m * (x1 - x_start); 
        }

    }
    else // step Y.
    { 
        int step = dy < 0 ? -1 : 1;
        int x_start = x1;
        int y_start = y1;
        float m = (float)dy/dx;
      
        for (int i = 0; i < ETER_ABS(dy); i++) {
           render_pixel(bitmap, x1, y1, color);
           y1+=step;
           x1 =x_start + (y1 - y_start) / m; 
        }
    }
}

internal void
render_hollow_rect(win32_offscreen_buffer bitmap, i32 x, i32 y, i32 width, i32 height, u32 color)
{
    render_line(bitmap, x, y, x+width, y, color);
    render_line(bitmap, x+width, y, x+width, y+height, color);
    render_line(bitmap, x+width, y+height, x, y+height, color);
    render_line(bitmap, x, y+height, x, y, color);
}

internal void 
win32_resize_dib_section(win32_offscreen_buffer* bitmap, int wwidth, int wheight)
{
    if (bitmap->memory) {
        VirtualFree(bitmap->memory, 0, MEM_RELEASE);
    }

    bitmap->bytes_per_pixel = 4;
    bitmap->width = wwidth;
    bitmap->height = wheight;
    
    bitmap->info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bitmap->info.bmiHeader.biWidth = bitmap->width;
    bitmap->info.bmiHeader.biHeight = -bitmap->height;
    bitmap->info.bmiHeader.biPlanes = 1;
    bitmap->info.bmiHeader.biBitCount = 32;
    bitmap->info.bmiHeader.biCompression = BI_RGB;

    size_t bytes = bitmap->bytes_per_pixel*(bitmap->width*bitmap->height);
    bitmap->memory = VirtualAlloc(NULL, bytes, MEM_COMMIT, PAGE_READWRITE);
    assert(bitmap->memory);
}

internal void win32_copy_buffer_to_window(win32_offscreen_buffer* bitmap, HDC dc, int wwidth, int wheight)
{
    SetStretchBltMode(dc, COLORONCOLOR);
    StretchDIBits(dc,
        0, 0, wwidth, wheight,
        0, 0, bitmap->width, bitmap->height,
        bitmap->memory, &bitmap->info,
        DIB_RGB_COLORS, SRCCOPY);
}

internal inline void enable_debug_console(void)
{
    if (!win32_console_open()) {
        POPUP_WARNING("Console failed to open!");
    }
    else
    {
        win32_console_write("[DEBUG]\n");
    }
}

// Windows entry point.
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow)
{
    unused(hPrevInstance);
    unused(lpCmdLine);
    unused(nCmdShow);
    enable_debug_console();

    enum {WND_WIDTH = 1920, WND_HEIGHT = 1080};
    win32_resize_dib_section(&Backbuffer, WND_WIDTH, WND_HEIGHT);

#pragma region wnd class and window creation
    // START WINDOW OPENING
    WNDCLASS wnd_class = {0};
    wnd_class.style = CS_VREDRAW|CS_HREDRAW;
    wnd_class.lpfnWndProc = WindowProc;
    wnd_class.hInstance = hInstance;
    wnd_class.lpszClassName = "EterWindowClass";

    if (RegisterClass(&wnd_class) == 0) {
        POPUP_WARNING("RegisterClass Failed!");
        return 1;
    }

    window = CreateWindowEx(
        0,
        wnd_class.lpszClassName,
        "EterEngine",
        WS_OVERLAPPEDWINDOW|WS_VISIBLE,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        WND_WIDTH,
        WND_HEIGHT,
        0,
        0,
        hInstance,
        0
    );

    if (window == NULL) {
        POPUP_WARNING("CreateWindowEx Failed!");
        return 1;
    }
#pragma endregion

    Win32InitDSound(window, 48000, 48000*sizeof(i16)*2);

    int Xoffset = 0;
    int Yoffset = 0;
    running = true;
    while (running)
    {
        MSG msg = {0};    
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) 
        {
            if (msg.message == WM_QUIT) {
                running = false;
            }
            TranslateMessage(&msg); 
            DispatchMessage(&msg);
        }

        if (einput_IsButtonPressed(BUTTON_ESCAPE)) {
            running = false;
        }

        render_gradient(&Backbuffer,Xoffset,Yoffset);

        HDC dc = GetDC(window);
        win32_wnd_dims dims = win32_get_window_dimensions(window);
        win32_copy_buffer_to_window(&Backbuffer, dc, dims.width, dims.height);
        ReleaseDC(window, dc);

        Xoffset++;
        if (Xoffset % 2 == 0) {
            Yoffset++;
        }

        einput_WipeKeyboardState();
    }

    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;
    switch (Msg)
    {
        // case WM_SIZE:
        // {
        //     win32_wnd_dims dims = win32_get_window_dimensions(hwnd);

        //     win32_console_write("[Window width: %d, Window height: %d]\n",
        //         dims.width, dims.height);
        // } break; 
        case WM_DESTROY:
        case WM_CLOSE:
        {
            running = false;
        } break;
        case WM_KEYDOWN:
        case WM_KEYUP:
        case WM_SYSKEYDOWN:
        case WM_SYSKEYUP:
        {
            win32_translate_input(wParam, lParam);
        } break;

        case WM_PAINT:
        {
           HDC dc = GetDC(hwnd);
           win32_wnd_dims dims = win32_get_window_dimensions(hwnd);
           PAINTSTRUCT ps; 
           BeginPaint(hwnd, &ps);
           win32_copy_buffer_to_window(&Backbuffer, dc, dims.width, dims.height);
           EndPaint(hwnd, &ps);
           ReleaseDC(hwnd, dc);
        } break;
        default:
        {
            return DefWindowProc(hwnd, Msg, wParam, lParam);
        } break;
    }
    return result;
} 

// TODO: linux translation of input.
internal void win32_translate_input(WPARAM wParam, LPARAM lParam)
{
    u16 vk_code = (wParam & 0xffff);       // extract low 16 bits.
    i32 key_flags = (lParam & 0xffffffff); // extract low 32 bits.

    // This returns the number based on the anded bit O.o
    // TODO: make sure that i can safely replace bool with b8 here.
    bool key_down = ((key_flags & (1<<31)) == 0);
    bool key_prev_down = ((key_flags & (1<<30)) != 0);

    b8* target_button_array = NULL;
    if (key_down && !key_prev_down)
    {
        target_button_array = gEterInput.kb.buttons_down;
    }
    else if (!key_down && key_prev_down)
    {
        target_button_array = gEterInput.kb.buttons_up;
    }
    else if (key_down && key_prev_down)
    {
        target_button_array = gEterInput.kb.buttons_held;
    }
    assert(target_button_array);  // NOTE: NOT REDUNDATNT
    
    u16 vk_remapped = 0;
    if (vk_code >= VK_LEFT && vk_code <= VK_DOWN) {
        vk_remapped = (vk_code-VK_LEFT) + BUTTON_ARROW_LEFT;
        target_button_array[vk_remapped] = true;
    }

    if (vk_code >= VK_F1 && vk_code <= VK_F12) {
        vk_remapped = (vk_code-VK_F1) + BUTTON_F1;
        target_button_array[vk_remapped] = true;
    }

    // 0x30 = 0_KEY | 0x39 = 9_KEY
    if (vk_code >= 0x30 && vk_code <= 0x39) {
        vk_remapped = (vk_code-0x30) + BUTTON_0;
        target_button_array[vk_remapped] = true;
    }

    // 0x41 = A_KEY | 0x5A = Z_KEY
    if (vk_code >= 0x41 && vk_code <= 0x5A) {
        vk_remapped = (vk_code-0x41) + BUTTON_A;
        target_button_array[vk_remapped] = true;
    }

    switch (vk_code)
    {
        case VK_SPACE:   { target_button_array[BUTTON_SPACE] = true; } break;
        case VK_ESCAPE:  { target_button_array[BUTTON_ESCAPE] = true; } break;
        case VK_OEM_3:   { target_button_array[BUTTON_TILDE] = true; } break;
        case VK_BACK:    { target_button_array[BUTTON_BACKSPACE] = true; } break;
        case VK_TAB:     { target_button_array[BUTTON_TAB] = true; } break;
        case VK_RETURN:  { target_button_array[BUTTON_RETURN] = true; } break;
        case VK_SHIFT:   { target_button_array[BUTTON_SHIFT] = true; } break;
        case VK_CONTROL: { target_button_array[BUTTON_CONTROL] = true; } break;
        case VK_MENU:    { target_button_array[BUTTON_ALT] = true; } break;
        default: { 
        } break;
    }
}
