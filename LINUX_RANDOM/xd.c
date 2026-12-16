#include <stdio.h>

#define INT int
#define MAIN main
#define VOID void
#define PAREN_OPEN (
#define PAREN_CLOSE )
#define BRACE_OPEN {
#define BRACE_CLOSE }
#define RETURN return
#define SEMICOLON ;
#define ZERO 0
#define FOR for
#define INCREMENT ++
#define DECREMENT --
#define EQUALS =
#define LESS_THAN <
#define MAKE_ARRAY(type, name, how_much) type name[how_much] SEMICOLON

#define HELLO_WORLD_STRING "Hello, world\n"
#define PRINT(x) printf(x)

#define FOR_BEGIN(num) FOR PAREN_OPEN INT i EQUALS ZERO SEMICOLON i \
LESS_THAN (num) SEMICOLON i INCREMENT PAREN_CLOSE BRACE_OPEN
#define FOR_END BRACE_CLOSE

INT MAIN PAREN_OPEN VOID PAREN_CLOSE 
BRACE_OPEN 
PRINT(HELLO_WORLD_STRING) SEMICOLON
RETURN ZERO SEMICOLON 
BRACE_CLOSE

