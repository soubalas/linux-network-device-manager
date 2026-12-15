CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
CPPFLAGS = -Iinclude

TARGETS = server client

COMMON_SRC = src/socket_utils.c
COMMON_HDR = include/socket_utils.h

.PHONY: all clean

all: $(TARGETS)

server: src/server.c $(COMMON_SRC) $(COMMON_HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/server.c $(COMMON_SRC) -o $@

client: src/client.c $(COMMON_SRC) $(COMMON_HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/client.c $(COMMON_SRC) -o $@

clean:
	rm -f $(TARGETS)
