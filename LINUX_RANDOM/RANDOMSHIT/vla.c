#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h>
#include <string.h>

struct len_string {
    int length;
    char data[8];
};

struct len_string *len_string_from_c_string(char *s)
{
    int len = strlen(s);

    // Allocate "len" more bytes than we'd normally need
    struct len_string *ls = malloc(sizeof *ls + len);

    ls->length = len;

    // Copy the string into those extra bytes
    memcpy(ls->data, s, len);

    return ls;
}

int main(int argc, char* argv[])
{

  struct len_string* str = len_string_from_c_string("HEHEHEHEHEEHEHE");

  printf("%s, %d", str->data, str->length);
  
  free(str);
  return 0;
}
