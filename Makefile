CC = gcc
CFLAGS = -Wall -Wextra -Werror -g

TARGETS = server client

.PHONY: all clean

all: $(TARGETS)

server: src/server.c
	$(CC) $(CFLAGS) $< -o $@

client: src/client.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
