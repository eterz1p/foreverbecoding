#include"input.h"
#include"my_types.h"

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

namespace {
  const TYPES::u32 BUFFER_LIMIT = 256;
}

namespace input {
  char* get(error* e)
  {
    if (!e) { return NULL; }
    e->type = error_type::NONE;

    char* buf = static_cast<char*>(calloc(BUFFER_LIMIT, sizeof(char))); // filled with '\0'
    if ( buf == NULL ) {
      e->type = error_type::FAILED_MEM_ALLOC;
      return NULL;
    }

    if ( fgets(buf, BUFFER_LIMIT, stdin) == NULL ) {
      if ( feof(stdin) ) {
        e->type = error_type::END_OF_FILE;
      } else {
        e->type = error_type::FAILED_READ_LINE;
      }
      free(buf);
      return NULL;
    }

    size_t len = strlen(buf); // len excluding '/0'

    if (len == BUFFER_LIMIT - 1 && buf[len - 1] != '\n') {
      e->type = error_type::BUFF_LIMIT_REACHED;
      free(buf);
      int ch;
      while ((ch = getchar()) != '\n' && ch != EOF); // clear input buffer
      return NULL;
    }

    if ( len > 1 && buf[len - 1] == '\n' ) {
      buf[len - 1] = '\0';
      len--;
    } else if ( len == 0 ) {
      e->type = error_type::EMPTY_BUFF_DETECTED;
      free(buf);
      return NULL;
    }

    // shrink to fit new size
    char* final_buf = static_cast<char*>(realloc(buf, len + 1));
    if ( !final_buf ) {
      e->type = error_type::FAILED_MEM_ALLOC;
      free(buf);
      return NULL;
    }
    return final_buf;
  }

  const char* get_error(const error* e)
  {
    if (!e || e->type == error_type::NONE) { return "Input error: Error NULL or error type NONE"; }
    switch (e->type)
    {
      case error_type::FAILED_READ_LINE: return "Input error: Failed to read line!";
      case error_type::FAILED_MEM_ALLOC: return "Input error: Memory allocation failed!";
      case error_type::EMPTY_BUFF_DETECTED: return "Input error: Empty buffer detected!";
      case error_type::BUFF_LIMIT_REACHED: return "Input error: Buffer limit reached!";
      case error_type::END_OF_FILE: return "Input error: EOF!";
      default: return "Input error: Unknown error!";
    }
  }
}
