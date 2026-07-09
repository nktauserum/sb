CC = gcc
CFLAGS = -Wall -Wextra -pedantic -g 
SRC = sb.c string.c
OBJ = $(SRC:.c=.o)
TARGET = sb

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
