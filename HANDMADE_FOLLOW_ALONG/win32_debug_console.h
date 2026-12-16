#ifndef WIN32_DEBUG_CONSOLE_H_
#define WIN32_DEBUG_CONSOLE_H_

#include <stdbool.h>

bool win32_console_open(void);
void win32_console_close(void);
void win32_console_write(const char* fmt, ...);

#endif /* WIN32_DEBUG_CONSOLE_H_ */