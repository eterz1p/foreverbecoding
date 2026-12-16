#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define DIAL_RANGE 100
#define DIAL_START 50

int main(void)
{
    FILE* f = fopen("code.txt", "r");
    if (f != NULL)
    {
        int zeros_found = 0;
        int dial = DIAL_START;

        char line[64];
        while (fgets(line, sizeof(line), f)) 
        {
            char* ptr = line;
            if (*ptr == 'R')
            {
                int val = atoi(++ptr);

                while (val > 0) {
                    dial = (dial + 1) % DIAL_RANGE;
                    if (dial == 0) zeros_found++;
                    val--;
                }
            } 
            else if (*ptr == 'L')
            {
                int val = atoi(++ptr);

                while (val > 0) {
                    int temp = (dial - 1) % DIAL_RANGE;
                    if (temp < 0)
                        dial = DIAL_RANGE + temp;
                    else
                        dial = temp;
                    if (dial == 0) zeros_found++;                   
                    val--;
                }
            }
            else
            {
               assert(0 && "Shoudl not happen??"); 
            }
        }

        printf("[PASSWORD: %d]\n", zeros_found);
        fclose(f);
        return 0;

    } 
    else 
    {
        fprintf(stderr, "File failed to open!");
        return 1;
    } 
}
