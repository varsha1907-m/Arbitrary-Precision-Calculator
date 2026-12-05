CC = gcc
CFLAGS = -Wall -Wextra -g

TARGET = apc

SOURCES = main.c list.c addition.c subtraction.c multiplication.c division.c

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

run: all
	./$(TARGET) 123456789 + 987654321