CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = microshell

all: $(TARGET)

$(TARGET): microshell.c
	$(CC) $(CFLAGS) microshell.c -o $(TARGET)

clean:
	rm -f $(TARGET)
