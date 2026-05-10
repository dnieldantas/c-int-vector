CC     = gcc
CFLAGS = -Wall -std=c11 -Iinclude

.PHONY: all demo clean

all: demo

demo:
	@mkdir -p bin
	$(CC) $(CFLAGS) -o bin/demo src/vector.c examples/demo.c
	./bin/demo

clean:
	rm -rf bin/