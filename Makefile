CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

all:
	$(CC) $(CFLAGS) src/main.c src/extract.c -o out

clean:
	rm -f out
