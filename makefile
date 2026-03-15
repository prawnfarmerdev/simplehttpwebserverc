CC = gcc
CFLAGS = -Wall -g -std=c11
TARGET = main
SOURCES = main.c

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET) *.o

.PHONY: run clean
