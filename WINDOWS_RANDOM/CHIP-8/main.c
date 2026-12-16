#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef uint32_t bool_u32;
typedef float f32;
typedef double f64;

#define CHIP_8_MEMORY_SIZE (4096)
#define CHIP_8_STACK_SIZE (16)
#define CHIP_8_DISPLAY_ROWS (32)
#define CHIP_8_DISPLAY_COLS (64)
#define CHIP_8_FONT_SIZE (5*16)
#define CHIP_8_TIMER_HZ (60)

enum 
{
    CHIP_8_REG_V0 = 0,
    CHIP_8_REG_V1,
    CHIP_8_REG_V2,
    CHIP_8_REG_V3,
    CHIP_8_REG_V4,
    CHIP_8_REG_V5,
    CHIP_8_REG_V6,
    CHIP_8_REG_V7,
    CHIP_8_REG_V8,
    CHIP_8_REG_V9,
    CHIP_8_REG_VA,
    CHIP_8_REG_VB,
    CHIP_8_REG_VC,
    CHIP_8_REG_VD,
    CHIP_8_REG_VE,
    CHIP_8_REG_VF,
    CHIP_8_REG_COUNT
};

enum 
{
    CHIP_8_KEY_1 = 0,
    CHIP_8_KEY_2,
    CHIP_8_KEY_3,
    CHIP_8_KEY_4,
    CHIP_8_KEY_Q,
    CHIP_8_KEY_W,
    CHIP_8_KEY_E,
    CHIP_8_KEY_R,
    CHIP_8_KEY_A,
    CHIP_8_KEY_S,
    CHIP_8_KEY_D,
    CHIP_8_KEY_F,
    CHIP_8_KEY_Z,
    CHIP_8_KEY_X,
    CHIP_8_KEY_C,
    CHIP_8_KEY_V,
    CHIP_8_KEY_COUNT
};

static const uint8_t chip_8_font[CHIP_8_FONT_SIZE] = 
{
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

static uint8_t chip_8_memory[CHIP_8_MEMORY_SIZE];
static uint8_t chip_8_display[CHIP_8_DISPLAY_ROWS][CHIP_8_DISPLAY_COLS];
static uint16_t chip_8_stack[CHIP_8_STACK_SIZE];
static uint8_t chip_8_registers[CHIP_8_REG_COUNT];
static uint8_t chip_8_key_state[CHIP_8_KEY_COUNT];

static uint8_t chip_8_delay_timer;
static uint8_t chip_8_sound_timer;
static uint16_t chip_8_pc;
static uint16_t chip_8_register_I;

static LARGE_INTEGER last_time;
f32 accumulator;

void chip8_print_memory(void)
{
    for (int i = 0; i < CHIP_8_MEMORY_SIZE; i++)
    {
        printf("0x%02X\n", chip_8_memory[i]);
    }
}

// static uint8_t chip_8_display[CHIP_8_DISPLAY_ROWS][CHIP_8_DISPLAY_COLS];
void chip8_draw_display(void)
{
    for (int i = 0; i < CHIP_8_DISPLAY_ROWS; i++)
    {
        for (int j = 0; j < CHIP_8_DISPLAY_COLS; j++)
        {
            uint8_t state = chip_8_display[i][j];
            if (state)
            {
                putchar('#');
            }
            else
            {
                putchar('E');
            }
        }
        putchar('\n');
    }
}

void chip8_clear_display(void)
{
}



int main(int argc, char** argv)
{
    if (argc < 2)
    {
        printf("CHIP_8: No rom provided.");
        return 1;
    }

    FILE* f = fopen(argv[1], "rb");
    if (f == NULL)
    {
        printf("CHIP_8: Failed to open a file.");
        return 1;
    }

    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (file_size > (CHIP_8_MEMORY_SIZE - 0x200))
    {
        printf("CHIP_8: ROM too large to fit in memory.\n");
        fclose(f);
        return 1;
    }

    fread(&chip_8_memory[0x200], 1, file_size, f); 
    fclose(f);

    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    f32 timer_interval = 1.0f / CHIP_8_TIMER_HZ; 

    memcpy(&chip_8_memory[0x50], chip_8_font, CHIP_8_FONT_SIZE);
    chip_8_pc = 0x200;

    chip8_print_memory();

    QueryPerformanceCounter(&last_time);
    for (;;)
    {
        // emulate here    
        uint16_t opcode = ((uint16_t)chip_8_memory[chip_8_pc] << 8 |
                           (uint16_t)(chip_8_memory[chip_8_pc+1]));
        chip_8_pc+=2;

        uint8_t instr = (opcode >> 12) & 0x0F; 
        uint8_t X = (opcode >> 8) & 0x0F;  
        uint8_t Y = (opcode >> 4) & 0x0F;
        uint8_t N = (opcode) & 0x0F;
        uint8_t NN = (opcode) & 0x00FF;        
        uint16_t NNN = (opcode) & 0x0FFF;        

        switch (instr)
        {
            case 0x0:
            {
                if (opcode == 0x00E0)
                {
                    memset(chip_8_display, 0, sizeof(chip_8_display));
                }
            } break;
            case 0x1:
            {   
                chip_8_pc = NNN; 
            } break;
            case 0x6:
            {
                chip_8_registers[X] = NN;
            } break;
            case 0x7:
            {
                chip_8_registers[X] += NN; 
            } break;
            case 0xA:
            {
                chip_8_register_I = NNN;
            } break;
            case 0xD:
            {
            } break;
            default: {   
            } break;

        }


        if (chip_8_sound_timer > 0)
        {
        }

        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        f32 elapsed_seconds = (f32)(now.QuadPart - last_time.QuadPart) / freq.QuadPart;
        last_time = now;
        accumulator += elapsed_seconds;


        while (accumulator >= timer_interval)
        {
            if (chip_8_delay_timer > 0)
            {
                chip_8_delay_timer--;
            }
            if (chip_8_sound_timer > 0)
            {
                chip_8_sound_timer--;
            }
            accumulator -= timer_interval;
            //printf("\033[H");
            printf("\033[2J\033[H");
            chip8_draw_display();
        }
    }

    
    return 0;
}