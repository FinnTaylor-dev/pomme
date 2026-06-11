CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude

SRC = src/main.c src/pomodoro.c
OBJ = $(SRC:src/%.c=build/%.o)
TARGET = build/pomodoro

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

build/%.o: src/%.c
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build

run: all
	./$(TARGET)

.PHONY: all clean run
