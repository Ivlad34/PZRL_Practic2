.PHONY: all test clean

CC = gcc
TARGET = sed_simplified
SOURCES = main.c operations.c
OBJECTS = main.o operations.o

main.o: main.c operations.h
	$(CC) -c main.c

operations.o: operations.c operations.h
	$(CC) -c operations.c

$(TARGET): $(OBJECTS)
	$(CC) -o $(TARGET) $(OBJECTS)

all: $(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

test: $(TARGET)
	sh test.sh ./$(TARGET)

