#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main(void)
{
	int client_fd;

	struct sockaddr_in server_addr = {0};

	/* Step 1: Create TCP socket */
	client_fd = socket(AF_INET, SOCK_STREAM, 0);

	if (client_fd == -1)
	{
		perror("Socket creation failed");
		return EXIT_FAILURE;
	}

	printf("Client socket FD: %d\n", client_fd);

	/* Step 2: Initialize destination address */
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(SERVER_PORT);

	int result = inet_pton(AF_INET,
			SERVER_IP,
			&server_addr.sin_addr);

	if (result != 1)
	{
		if (result == 0)
		{
			fprintf(stderr, "Invalid server IP address\n");
		}
		else
		{
			perror("inet_pton failed");
		}

		close(client_fd);
		return EXIT_FAILURE;
	}

	/* Step 3: Connect to the server */
	printf("Connecting to %s:%d...\n",
			SERVER_IP, SERVER_PORT);

	if (connect(client_fd,
				(struct sockaddr *)&server_addr,
				sizeof(server_addr)) == -1)
	{
		perror("Connection failed");
		close(client_fd);
		return EXIT_FAILURE;
	}

	printf("Connected to server successfully\n");

	/* Step 4: Send a message to the server */
	const char *message = "Hello from C client\n";

	size_t message_len = strlen(message);
	size_t total_sent = 0;

	while (total_sent < message_len)
	{
		ssize_t bytes_sent = send(
				client_fd,
				message + total_sent,
				message_len - total_sent,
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
			return EXIT_FAILURE;
		}

		total_sent += (size_t)bytes_sent;
	}

	printf("Sent %zu bytes to server\n", total_sent);

	/* Step 5: Receive the echo response */
	char buffer[BUFFER_SIZE];
	size_t total_received = 0;

	printf("Waiting for server response...\n");

	while (total_received < message_len)
	{
		ssize_t bytes_received = recv(
				client_fd,
				buffer + total_received,
				message_len - total_received,
				0);

		if (bytes_received == -1 && errno == EINTR)
		{
			continue;
		}

		if (bytes_received == -1)
		{
			perror("Receive failed");
			close(client_fd);
			return EXIT_FAILURE;
		}

		if (bytes_received == 0)
		{
			fprintf(stderr, "Server closed connection before complete response\n");
			close(client_fd);
			return EXIT_FAILURE;
		}

		total_received += (size_t)bytes_received;
	}

	buffer[total_received] = '\0';

	printf("Received %zu bytes from server\n", total_received);
	printf("Server response: %s\n", buffer);

	/* Step 6: Validate the echo response */
	if (memcmp(buffer, message, message_len) != 0)
	{
		fprintf(stderr, "Echo validation failed\n");
		close(client_fd);
		return EXIT_FAILURE;
	}

	printf("Echo validation successful\n");

	/* Step 7: Close socket */
	close(client_fd);

	printf("Client stopped\n");

	return EXIT_SUCCESS;
}
