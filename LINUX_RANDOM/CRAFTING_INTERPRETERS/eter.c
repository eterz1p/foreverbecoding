#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    char** items;
    size_t count;
    size_t capacity;
} eterDynamicArray;

unsigned char* file_in_memory;

int main(int argc, char* argv[])
{
    if (argc < 2) {
        printf("[REPL]\n");
        for (;;) {
            char buffer[2048];
            fprintf(stdout, "> ");
            char* cos = fgets(buffer, sizeof(buffer), stdin);
            if (cos == NULL) { break; }
            fprintf(stdout, "[YOU TYPED]: %s", buffer);
        }
    }
    else if (argc == 2) {
        printf("[RUN PROVIDED SCRIPT]\n");
        
        FILE* script = fopen(argv[1], "rb");
        if (script == NULL) {
            printf("Failed to open provided file '%s'. Exiting.\n", argv[1]);
            exit(1); 
        }

        printf("File '%s' opened succesfuly!\n", argv[1]);

        fseek(script, 0L, SEEK_END);
        long size = ftell(script);
        fseek(script, 0L, SEEK_SET);

        if (size < 0) {
            printf("Failed determining file size of '%s'. Exiting.\n", argv[1]);
            fclose(script);
            exit(1);
        }
        else if (size >= (100*1024*1024)) { // One mebibyte equals 1024 x 1024 bytes = 1,048,576 bytes
            printf("Provided file: '%s' exeeds 100MiB in size. Exiting.\n", argv[1]);
            fclose(script);
            exit(1);
        }
        
        file_in_memory = malloc(size + 1);
        if (file_in_memory == NULL) {
            printf("Memory allocation for contents of file '%s' failed! Exiting.\n", argv[1]);
            fclose(script);
            exit(1);
        }

        fread(file_in_memory, 1, size, script);
        file_in_memory[size] = '\0';
        fclose(script);

        printf("[FILE => %s]\n", file_in_memory);

        int i = 0;
        char c = file_in_memory[i];
        while (c != '\0') {

            if (isspace(c)) { // if white character. // here fill the dynamic array breaking words by whitspaces.
                if (c == ' ') { printf("@"); }
                else if (c == '\n') { printf("#"); }
            }
            else
            {
                printf("%c", c);
            }
            i++;
            c = file_in_memory[i];
        }


    }
    else
    {
        printf("[Usage: './eter [script]' OR './eter' for REPL]\n");
        return 1;
    }
    return 0;
}
// FILE *file = fopen("data.txt", "r");
// if (file == NULL) {
//     perror("fopen");
//     return 1;
// }
//
// char line[256];
// while (fgets(line, sizeof(line), file) != NULL) {
//     // Process the line
//     printf("%s", line);
// }
//
// fclose(file);
