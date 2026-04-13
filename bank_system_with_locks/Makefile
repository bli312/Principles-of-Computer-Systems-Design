# CC = clang
# CFLAGS = -Wall -Wextra -Werror -pedantic

# PROGRAMS = \
# 	main_bank \
# # 	tail \

# all: $(PROGRAMS)

# $(PROGRAMS): main_bank.o bank.o
# 	$(CC) $(CFLAGS) main_bank.o bank.o -o $(PROGRAMS)

# bank.o: bank.c bank.h
# 	$(CC) $(CFLAGS) -c bank.c

# main_bank.o: main_bank.c bank.h
# 	$(CC) $(CFLAGS) -c main_bank.c

# clean:
# 	rm -f $(PROGRAMS) *.o

CC = clang
CFLAGS = -Wall -Wextra -Werror -pedantic -pthread

all: bank.o

bank.o: bank.c bank.h
	$(CC) $(CFLAGS) -c bank.c -o bank.o

clean:
	rm -f bank.o