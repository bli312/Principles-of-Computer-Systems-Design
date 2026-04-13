CC = clang
CFLAGS = -Wall -Wextra -Werror -pedantic

PROGRAMS = \
	head \
	tail \

all: $(PROGRAMS)

head: head.c
	$(CC) $(CFLAGS) head.c -o head

tail: tail.c
	$(CC) $(CFLAGS) tail.c -o tail

clean:
	rm -f $(PROGRAMS) *.o
