PROGRAM= menu
CC= gcc
STD= -std=c99
CFLAGS= -c -g -Wall -Werror -Wextra
LFLAGS= -lncurses -lpanel
OBJS= menu.o

all: $(PROGRAM)

$(PROGRAM): $(OBJS)
	$(CC) -o $(PROGRAM) $(OBJS) $(LFLAGS) 

%.o: %.c
	$(CC) $(STD) $(CFLAGS) -o $@ $<

menu.o: menu.c

clean:
	rm -f $(OBJS) $(PROGRAM)

.PHONY: all clean
