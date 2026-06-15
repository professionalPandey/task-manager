CC = clang
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wformat=2 -Iinclude
LDFLAGS =
SRC = src/main.c src/task.c src/file.c src/utils.c
TARGET = taskmanager

.PHONY: all clean distclean test run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

tests/test_task: tests/test_task.c src/task.c src/file.c src/utils.c
	$(CC) $(CFLAGS) $^ -o $@

test: tests/test_task
	./tests/test_task

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) tests/test_task
	rm -f data/test_tasks.dat

distclean: clean
	rm -f data/tasks.dat
