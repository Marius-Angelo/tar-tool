CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

all:
	$(CC) $(CFLAGS) src/main.c src/extract.c src/archive.c -o out

clean:
	rm -f out
