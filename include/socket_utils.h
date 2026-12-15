#ifndef SOCKET_UTILS_H
#define SOCKET_UTILS_H

#include <stddef.h>

/*
 * Send exactly len bytes through a connected socket.
 *
 * Returns:
 *   0  on success
 *  -1  on failure, with errno set
 *
 * Socket ownership remains with the caller.
 */
int send_all(int fd, const void *buffer, size_t len);

/*
 * Receive exactly len bytes from a connected socket.
 *
 * Returns:
 *   0  on success
 *  -1  on failure or premature EOF, with errno set
 *
 * Socket ownership remains with the caller.
 */
int recv_exact(int fd, void *buffer, size_t len);

#endif
