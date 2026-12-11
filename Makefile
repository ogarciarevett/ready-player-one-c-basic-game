CC      := cc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -Werror -Iinclude
TARGET  := build/oasis_game
SRCS    := src/main.c src/game.c src/storage.c src/ui.c
OBJS    := $(SRCS:src/%.c=build/%.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS) | build
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build storage.txt oasis.txt
