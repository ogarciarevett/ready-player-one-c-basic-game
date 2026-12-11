CC           := cc
CFLAGS       := -std=c11 -Wall -Wextra -Wpedantic -Werror -Iinclude
TARGET       := build/oasis_game
TEST_TARGET  := build/oasis_tests
SRCS         := src/main.c src/game.c src/storage.c src/ui.c
TEST_SRCS    := tests/test_game.c src/game.c src/storage.c src/ui.c
OBJS         := $(SRCS:src/%.c=build/%.o)
TEST_CFLAGS  := $(CFLAGS) -DSTORAGE_FILE='"tests/mock_storage.txt"' -DHISTORY_FILE='"tests/mock_oasis.txt"'

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(OBJS) | build
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET)

test: | build
	$(CC) $(TEST_CFLAGS) -o $(TEST_TARGET) $(TEST_SRCS)
	./$(TEST_TARGET)

clean:
	rm -rf build storage.txt oasis.txt tests/mock_storage.txt tests/mock_oasis.txt
