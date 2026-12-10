#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER_PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

int main(void)
{
	int server_fd;
	int client_fd;
	int opt = 1;

	struct sockaddr_in server_addr = {0};
	struct sockaddr_in client_addr = {0};

	socklen_t client_len = sizeof(client_addr);

	char client_ip[INET_ADDRSTRLEN];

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
	printf("Waiting for client connection...\n");

	/* Step 5: Accept a client connection */
	client_fd = accept(
			server_fd,
			(struct sockaddr *)&client_addr,
			&client_len);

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
		close(server_fd);
		return EXIT_FAILURE;
	}

	printf("Client connected successfully\n");

	printf("Client IP: %s\n", client_ip);

	printf("Client port: %u\n",
			(unsigned int)ntohs(client_addr.sin_port));

	printf("Connected socket FD: %d\n", client_fd);

	char buffer[BUFFER_SIZE];
	ssize_t bytes_received;

	printf("Waiting for client data...\n");

	do
	{
		bytes_received = recv(client_fd,
				buffer,
				sizeof(buffer) - 1,
				0);
	} while (bytes_received == -1 && errno == EINTR);

	if (bytes_received == -1)
	{
		perror("Receive failed");
		close(client_fd);
		close(server_fd);
		return EXIT_FAILURE;
	}

	if (bytes_received == 0)
	{
		printf("Client disconnected\n");
	}
	else
	{
		buffer[bytes_received] = '\0';

		printf("Received %zd bytes\n", bytes_received);
		printf("Client message: %s\n", buffer);

		size_t total_sent = 0;

		while (total_sent < (size_t)bytes_received)
		{
			ssize_t bytes_sent = send(
					client_fd,
					buffer + total_sent,
					(size_t)bytes_received - total_sent,
					MSG_NOSIGNAL);

			if (bytes_sent == -1 && errno == EINTR)
			{
				continue;
			}

			if (bytes_sent <= 0)
			{
				if (bytes_sent == -1)
				{
					perror("Send failed");
				}
				else
				{
					fprintf(stderr, "Send made no progress\n");
				}

				close(client_fd);
				close(server_fd);

				return EXIT_FAILURE;
			}

			total_sent += (size_t)bytes_sent;
		}

		printf("Echoed %zu bytes to client\n", total_sent);
	}

	/* Step 6: Close sockets */
	close(client_fd);
	close(server_fd);

	printf("Server stopped\n");

	return EXIT_SUCCESS;
}
