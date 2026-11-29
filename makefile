CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -g 
SRC = $(wildcard *.c)
OBJ = $(SRC:.c=.o)
TARGET = overall

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $^ -o $@

run: $(TARGET)
	./$(TARGET)

check: $(SRC)
	$(CC) $(CFLAGS) -Werror -fsyntax-only $(SRC)
	@echo "Correct structure , Without warning and error"
# Preprocessor process 
preprocess: $(SRC)
	$(CC) -E $(SRC) -o overall.i

clean:
	rm -f $(TARGET) overall.i overall.o

.PHONY: all run check preprocess clean


