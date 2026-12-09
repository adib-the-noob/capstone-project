CC       = gcc
CFLAGS  ?= -std=c99 -Wall -Wextra
SRC      = $(wildcard src/*.c)
TARGET   = library_management

$(TARGET): $(SRC) $(wildcard src/*.h)
	$(CC) $(CFLAGS) -o $@ $(SRC)

TEST_TARGET = run_tests
TEST_SRC    = tests/test_main.c $(filter-out src/main.c,$(SRC))

$(TEST_TARGET): $(TEST_SRC) $(wildcard src/*.h)
	$(CC) $(CFLAGS) -o $@ $(TEST_SRC)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe $(TEST_TARGET) $(TEST_TARGET).exe

.PHONY: clean test
