CC = gcc
CFLAGS = -Wall -Wextra -Werror -g

TARGET = server
SRC = src/server.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
