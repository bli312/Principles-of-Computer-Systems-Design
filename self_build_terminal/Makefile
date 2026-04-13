CC = clang
CFLAGS = -Wall -Wextra -Werror -pedantic

PROGRAMS = \
	slugterm \
# 	tail \

all: $(PROGRAMS)

slugterm: slugterm.c
	$(CC) $(CFLAGS) slugterm.c -o slugterm

# tail: tail.c
# 	$(CC) $(CFLAGS) tail.c -o tail

clean:
	rm -f $(PROGRAMS) *.o