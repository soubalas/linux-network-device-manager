#include "socket_utils.h"

#include <sys/socket.h>
#include <errno.h>

int send_all(int fd, const void *buffer, size_t len)
{
	const unsigned char *data = buffer;

	size_t total_sent = 0;

	while (total_sent < len)
	{
		ssize_t bytes_sent = send(
				fd,
				data + total_sent,
				len - total_sent,
				MSG_NOSIGNAL
				);

		if (bytes_sent == -1 && errno == EINTR)
		{
			continue;
		}

		if (bytes_sent == -1)
		{
			return -1;
		}

		if (bytes_sent == 0)
		{
			errno = EIO;
			return -1;
		}

		total_sent += (size_t)bytes_sent;
	}

	return 0;
}

int recv_exact(int fd, void *buffer, size_t len)
{
	unsigned char *data = buffer;

	size_t total_received = 0;

	while (total_received < len)
	{
		ssize_t bytes_received = recv(
				fd,
				data + total_received,
				len - total_received,
				0
				);

		if (bytes_received == -1 && errno == EINTR)
		{
			continue;
		}

		if (bytes_received == -1)
		{
			return -1;
		}

		if (bytes_received == 0)
		{
			errno = EPROTO;
			return -1;
		}

		total_received += (size_t)bytes_received;
	}

	return 0;
}
