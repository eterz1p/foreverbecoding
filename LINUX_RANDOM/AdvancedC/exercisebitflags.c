#include <stdio.h>



typedef unsigned int t_display_settings;

#define SETTING_FULLSCREEN (1 << 0)
#define SETTING_VSYNC      (1 << 1)
#define SETTING_HDR        (1 << 2)
#define SETTING_SUBTITLES  (1 << 3)

void print_settings(t_display_settings settings)
{
    printf("Settings: ");
    printf("Fullscreen:%s ", (settings & SETTING_FULLSCREEN) ? "ON" : "OFF");
    printf("VSync:%s ", (settings & SETTING_VSYNC) ? "ON" : "OFF");
    printf("HDR:%s ", (settings & SETTING_HDR) ? "ON" : "OFF");
    printf("Subtitles:%s", (settings & SETTING_SUBTITLES) ? "ON" : "OFF");
    printf("\n");
}

void exercise3(void)
{
    printf("\n=== EXERCISE 3: Display Settings ===\n");
    
    // Start with VSync and Subtitles enabled
    t_display_settings settings = SETTING_VSYNC | SETTING_SUBTITLES;
    print_settings(settings);
    
    // TODO: User toggles fullscreen (turn it on)
    // settings ???
    settings |= SETTING_FULLSCREEN;
    print_settings(settings);
    
    // TODO: User toggles fullscreen again (turn it off)
    // settings ???
    settings ^= SETTING_FULLSCREEN;
    print_settings(settings);
    
    // TODO: User toggles HDR (turn it on)
    // settings ???
    settings ^= SETTING_HDR;
    print_settings(settings);
    
    // TODO: User disables all settings at once (clear everything)
    // settings = ???
    settings &= ~settings;
    print_settings(settings);
}

int main(void)
{
  exercise3();
  return 0;
}
