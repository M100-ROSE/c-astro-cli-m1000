CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

astro: main.c astro.c astro.h
	$(CC) $(CFLAGS) main.c astro.c -o astro -lm

test: tests/test_astro.c astro.c astro.h
	$(CC) $(CFLAGS) tests/test_astro.c astro.c -o test_astro -lm
	./test_astro

clean:
	rm -f astro test_astro *.o

.PHONY: test clean
