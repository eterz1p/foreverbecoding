#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_NAMES 1000

char* name_first[TOTAL_NAMES];
char* name_last[TOTAL_NAMES];

int main(void)
{
  FILE* file = fopen("names.dat", "r");
  if (file == NULL)
    return 1;
  
  char* line = NULL;
  size_t size = 0;
  size_t len = 0;
 
  size_t count = 0;
  while ((len = getline(&line, &size, file)) != -1) {
    size_t new_len = len - 1;
    line[new_len] = '\0';
    printf("Line length: %zd, Buffer size: %zu, Content: %s\n", new_len, size, line);
   
    char* first = strtok(line, " ");
    char* last = strtok(NULL, " ");

    if (first != NULL && last != NULL) {
      name_first[count] = strdup(first);
      name_last[count] = strdup(last);
      count++;
    } 
}

  free(line);
  fclose(file);

  FILE* names = NULL;
  FILE* surenames = NULL;

  names = fopen("firsts.dat", "w");
  if (names == NULL)
    return 1;




  for (int i = 0; i < count; i++) {
    free(name_first[i]);
    free(name_last[i]);
  }

  return 0;
}
