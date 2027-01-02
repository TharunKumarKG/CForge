CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude

MODULES := $(patsubst src/%.c,%,$(wildcard src/*.c))
LIBS := $(MODULES:%=lib/lib%.a)

all: $(LIBS) libcforge.a

build lib:
	mkdir -p $@

build/%.o: src/%.c $(wildcard include/cforge/*.h) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# one library per module; a library also holds the modules it depends on
lib/libqueue.a: build/deque.o
lib/libstatistics.a: build/arraylist.o
lib/libmatrixd.a: build/algebra.o
lib/libmatrix.a: build/matrixd.o build/algebra.o

lib/lib%.a: build/%.o | lib
	$(AR) rcs $@ $^

libcforge.a: $(MODULES:%=build/%.o)
	$(AR) rcs $@ $^

test: libcforge.a
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_all.c libcforge.a -lm -o build/test_all
	./build/test_all

demo: libcforge.a
	$(CC) $(CPPFLAGS) $(CFLAGS) examples/demo.c libcforge.a -lm -o build/demo
	./build/demo

clean:
	rm -rf build lib libcforge.a

.PHONY: all test demo clean
