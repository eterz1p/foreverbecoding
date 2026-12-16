/*8086 decoder*/
#include <stdlib.h>
#include <stdio.h>

#define log_n_flush(msg) do { \
    fprintf(stderr, "[log_n_flush: %s]\n", (msg)); fflush(stderr); \
} while (0)

#define OPCODE_MOV 0b100010

typedef struct {
    const char* name;
} reg_t;

static reg_t byte_regs[] = 
{
    {"al"},
    {"cl"},
    {"dl"},
    {"bl"},
    {"ah"},
    {"ch"},
    {"dh"},
    {"bh"},
};

static reg_t word_regs[] = 
{
    {"ax"},
    {"cx"},
    {"dx"},
    {"bx"},
    {"sp"},
    {"bp"},
    {"si"},
    {"di"},
};

int main(void)
{
    FILE* fp = fopen("test", "rb");
    if (fp != NULL)
    {
        unsigned char bits[2];
        fread(bits, 2, 1, fp);

        unsigned char* start;
        unsigned char* end;

        start = bits;
        end = start + sizeof(bits);

        int instruction_lenght = 0;

        while (start < end)
        {
            unsigned char op_code = (*start >> 2);
            switch (op_code)
            {
                case OPCODE_MOV: // 0b100010
                // MOV 100010dw
                {
                    log_n_flush("OPCODE MOV");

                    unsigned char first = *start;
                    unsigned char second = *(start+1);

                    unsigned char d = (first & 0b00000010) >> 1;
                    unsigned char w = (first & 0b00000001);
                    unsigned char mod = (second & 0b11000000) >> 6;
                    unsigned char reg = (second & 0b00111000) >> 3;
                    unsigned char rm = (second & 0b00000111);

                    reg_t* register_names = w ? word_regs : byte_regs;

                    if (mod == 0b00) {
                        log_n_flush("mod 0b00");
                    }
                    else if (mod == 0b01) {
                        log_n_flush("mod 0b01");
                    }
                    else if (mod == 0b10) {
                        log_n_flush("mod 0b10");
                    }
                    else if (mod == 0b11) {
                        log_n_flush("mod 0b11");
                        const char* dest = d ? register_names[reg].name : register_names[rm].name;
                        const char* src  = d ? register_names[rm].name  : register_names[reg].name;
                        fprintf(stderr, "bits 16\n");
                        fprintf(stderr, "mov %s, %s\n", dest, src);
                        fflush(stderr);
                    }
                    else
                    {
                        log_n_flush("unexpected?");
                        abort();
                    }

                    instruction_lenght = 2;

                } break;
                default: { 
                    instruction_lenght = 1;
                    log_n_flush("unknown opcode, skip to next byte");
                } break;
            }
            start+=instruction_lenght;
        }

        fclose(fp);
        return 0;
    }

    log_n_flush("File could not open!");
    return 1;
}
