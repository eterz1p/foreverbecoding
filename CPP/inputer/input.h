#ifndef INPUT_H
#define INPUT_H
#include"my_types.h"

namespace input {

  enum class error_type : TYPES::u8 {
    NONE = 0,
    FAILED_MEM_ALLOC,
    FAILED_READ_LINE,
    BUFF_LIMIT_REACHED,
    EMPTY_BUFF_DETECTED,
    END_OF_FILE,
  };

  struct error {
    error_type type = error_type::NONE;
  };

  char* get(error* e);
  const char* get_error(const error* e);
}

#endif