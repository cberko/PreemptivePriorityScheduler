CFLAGS ?= -O2 -Wall -Wextra
CFLAGS += -std=c11

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)

scheduler: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

build/%.o: src/%.c $(wildcard src/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

test: scheduler
	@tests/run.sh

clean:
	rm -rf build scheduler

.PHONY: test clean
