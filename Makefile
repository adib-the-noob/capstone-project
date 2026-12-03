CC       = gcc
CFLAGS  ?= -std=c99 -Wall -Wextra
SRC      = $(wildcard src/*.c)
TARGET   = library_management

$(TARGET): $(SRC) $(wildcard src/*.h)
	$(CC) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: clean
