#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

uint64_t g_password;

void find_bad_ids_in_range(uint64_t first_id, uint64_t second_id)
{
    char buffer[128];
    for (uint64_t current = first_id; current <= second_id; current++) {
        sprintf(buffer, "%" PRIu64, current);

        size_t len = strlen(buffer);
        if (len & 1) { // if odd (not breakable into two parts).
            continue; 
        }
        
        uint64_t first_part = 0;
        uint64_t second_part = 0;
        
        char f_buffer[128];
        char s_buffer[128];
        int count = 0;


        // MEMCPY YOU IDIOT!.
        for (size_t i = 0; i < len; i++) {
            if (i < len/2)
            {
                f_buffer[i] = buffer[i];
            }
            else
            {
                s_buffer[count++] = buffer[i];
            }
        }
        
        f_buffer[len/2] = '\0';
        s_buffer[count] = '\0';
       
        first_part = strtoll(f_buffer, NULL, 10);
        second_part = strtoll(s_buffer, NULL, 10);
        
        if (first_part == second_part) {
            printf("[FOUND!: %llu]\n", current);
            g_password += current;
        }


    }

}


int main(void)
{
    FILE* f = fopen("input.txt", "r");
    if (f)
    {
        char buffer[64];

        int c;
        int count = 0;

        uint64_t first_id = 0;
        uint64_t second_id = 0;
        while ((c = fgetc(f)) != EOF) {
    
            if (c == '-') 
            {
                buffer[count] = '\0';
                count = 0;
                first_id = strtoll(buffer, NULL, 10);                
            }

            else if (c == ',')
            {
                buffer[count] = '\0';
                count = 0;
                second_id = strtoll(buffer, NULL, 10);                
                
                printf("%llu-%llu\n", first_id, second_id);

                find_bad_ids_in_range(first_id, second_id);
            }
            else
            {
                buffer[count++] = c;
            }

       }
        // After loop: process last range
        if (count > 0) {
            buffer[count] = '\0';
            second_id = strtoll(buffer, NULL, 10);
            printf("%llu-%llu\n", first_id, second_id);

            find_bad_ids_in_range(first_id, second_id);
        }
    

        printf("%llu", g_password);
        fclose(f);
        return 0;
    }
    else
    {
        fprintf(stderr, "Failed to open file!\n");
        return 1;
    }
}   
