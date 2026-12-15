#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#include "socket_utils.h"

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

	/* Step 4: Interactive client communication */

	char message[BUFFER_SIZE];
	char buffer[BUFFER_SIZE];

	printf("Enter messages to send to the server.\n");
	printf("Press Ctrl+D to disconnect.\n\n");

	while (1)
	{
		printf("Enter message: ");
		fflush(stdout);

		/* Read user input */

		if (fgets(message, sizeof(message), stdin) == NULL)
		{
			if (ferror(stdin))
			{
				perror("Input failed");
				close(client_fd);
				return EXIT_FAILURE;
			}

			printf("\nEnd of input detected\n");
			break;
		}

		size_t message_len = strlen(message);

		/* Detect oversized input */

		if (message_len == sizeof(message) - 1 &&
				message[message_len - 1] != '\n')
		{
			int ch;

			while ((ch = getchar()) != '\n' && ch != EOF)
			{
				/* Discard remaining input */
			}

			if (ferror(stdin))
			{
				perror("Input failed");
				close(client_fd);
				return EXIT_FAILURE;
			}

			fprintf(stderr, "Input too long. Try again.\n");
			continue;
		}

		/* Send user message */

		if (send_all(client_fd, message, message_len) == -1)
		{
			perror("Send failed");
			close(client_fd);
			return EXIT_FAILURE;
		}

		printf("Sent %zu bytes to server\n", message_len);

		/* Receive the echo response */

		if (recv_exact(client_fd, buffer, message_len) == -1)
		{
			perror("Receive failed");
			close(client_fd);
			return EXIT_FAILURE;
		}

		buffer[message_len] = '\0';

		printf("Received %zu bytes from server\n", message_len);

		printf("Server response: %s", buffer);

		if (message_len > 0 &&
				buffer[message_len - 1] != '\n')
		{
			printf("\n");
		}

		/* Validate the echo response */

		if (memcmp(buffer, message, message_len) != 0)
		{
			fprintf(stderr, "Echo validation failed\n");
			close(client_fd);
			return EXIT_FAILURE;
		}

		printf("Echo validation successful\n\n");
	}

	/* Step 5: Close socket */

	close(client_fd);

	printf("Client stopped\n");

	return EXIT_SUCCESS;

}
