CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = huffman

all: $(TARGET)

$(TARGET): main.c huffman.c huffman.h
	$(CC) $(CFLAGS) main.c huffman.c -o $(TARGET) -lm

clean:
	rm -f $(TARGET)
