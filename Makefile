CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude
OBJ := $(patsubst src/%.c,build/%.o,$(wildcard src/*.c))

all: libcforge.a

build:
	mkdir -p build

build/%.o: src/%.c $(wildcard include/cforge/*.h) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

libcforge.a: $(OBJ)
	$(AR) rcs $@ $^

test: libcforge.a
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_all.c libcforge.a -lm -o build/test_all
	./build/test_all

demo: libcforge.a
	$(CC) $(CPPFLAGS) $(CFLAGS) examples/demo.c libcforge.a -lm -o build/demo
	./build/demo

clean:
	rm -rf build libcforge.a

.PHONY: all test demo clean
