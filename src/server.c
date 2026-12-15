#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#include "socket_utils.h"

#define SERVER_PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

static int handle_client(int client_fd)
{
	char buffer[BUFFER_SIZE];

	while (1)
	{
		ssize_t bytes_received;

		printf("Waiting for client data...\n");

		do
		{
			bytes_received = recv(
					client_fd,
					buffer,
					sizeof(buffer) - 1,
					0
					);
		} while (bytes_received == -1 && errno == EINTR);

		if (bytes_received == -1)
		{
			perror("Receive failed");
			return -1;
		}

		if (bytes_received == 0)
		{
			printf("Client disconnected\n");
			return 0;
		}

		buffer[bytes_received] = '\0';

		printf("Received %zd bytes\n", bytes_received);
		printf("Client message: %s\n", buffer);

		if (send_all(client_fd,
					buffer,
					(size_t)bytes_received) == -1)
		{
			perror("Send failed");
			return -1;
		}

		printf("Echoed %zd bytes to client\n", bytes_received);

	}
}

int main(void)
{
	int server_fd;
	int opt = 1;

	struct sockaddr_in server_addr = {0};

	/* Step 1: Create TCP socket */
	server_fd = socket(AF_INET, SOCK_STREAM, 0);

	if (server_fd == -1)
	{
		perror("Socket creation failed");
		return EXIT_FAILURE;
	}

	/* Allow local address reuse */
	if (setsockopt(server_fd, SOL_SOCKET,
				SO_REUSEADDR, &opt,
				sizeof(opt)) == -1)
	{
		perror("setsockopt failed");
		close(server_fd);
		return EXIT_FAILURE;
	}

	/* Step 2: Initialize server address */
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(SERVER_PORT);
	server_addr.sin_addr.s_addr =
		htonl(INADDR_LOOPBACK);

	/* Step 3: Bind socket */
	if (bind(server_fd,
				(struct sockaddr *)&server_addr,
				sizeof(server_addr)) == -1)
	{
		perror("Bind failed");
		close(server_fd);
		return EXIT_FAILURE;
	}

	/* Step 4: Listen for connections */
	if (listen(server_fd, BACKLOG) == -1)
	{
		perror("Listen failed");
		close(server_fd);
		return EXIT_FAILURE;
	}

	printf("Server listening on 127.0.0.1:%d\n",
			SERVER_PORT);

	printf("Listening socket FD: %d\n", server_fd);

	/* Step 5: Accept and handle clients continuously */

	while (1)
	{
		struct sockaddr_in client_addr = {0};

		socklen_t client_len = sizeof(client_addr);

		char client_ip[INET_ADDRSTRLEN];

		int client_fd;

		printf("Waiting for client connection...\n");

		do
		{
			client_len = sizeof(client_addr);

			client_fd = accept(
					server_fd,
					(struct sockaddr *)&client_addr,
					&client_len
					);

		} while (client_fd == -1 && errno == EINTR);

		if (client_fd == -1)
		{
			perror("Accept failed");
			close(server_fd);
			return EXIT_FAILURE;
		}

		/* Convert client IP to readable format */

		if (inet_ntop(AF_INET,
					&client_addr.sin_addr,
					client_ip,
					sizeof(client_ip)) == NULL)
		{
			perror("inet_ntop failed");
			close(client_fd);
			continue;
		}

		printf("Client connected successfully\n");

		printf("Client IP: %s\n", client_ip);

		printf("Client port: %u\n",
				(unsigned int)ntohs(client_addr.sin_port));

		printf("Connected socket FD: %d\n", client_fd);

		/* Handle client communication */

		int result = handle_client(client_fd);

		if (result == -1)
		{
			fprintf(stderr, "Client communication failed\n");
		}

		/* Release the connected socket */

		if (close(client_fd) == -1)
		{
			perror("Client socket close failed");
		}

		printf("Client session ended\n\n");
	}
}
