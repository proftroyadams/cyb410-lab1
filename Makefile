CC = gcc
CFLAGS = -std=c11 -g -O0

test: test_release
	./test_release

test_release: release.c test_release.c release.h
	$(CC) $(CFLAGS) -o $@ release.c test_release.c

clean:
	rm -f test_release

.PHONY: test clean
