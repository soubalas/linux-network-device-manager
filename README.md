# Linux Network Device Manager

A Linux-based network device management application developed in C using POSIX sockets, TCP/IP networking and Linux system programming.

## Project Overview

This project aims to implement a multithreaded TCP client-server application for managing simulated network device configurations.

It demonstrates practical concepts in network programming, modular software design, defensive programming, resource management, concurrent software design and Linux system programming.

The current development milestone provides a persistent TCP echo server and an interactive native C client, supported by reusable socket communication utilities.

## Current Features

### TCP Server

- IPv4 TCP socket creation using POSIX socket APIs.
- Socket binding and listening on the loopback interface.
- Client connection handling using `accept()`.
- Socket configuration using `SO_REUSEADDR`.
- Client IP address and port identification.
- Host and network byte-order conversion.
- Persistent TCP communication supporting multiple messages per connection.
- Sequential handling of multiple client connections without restarting the server.
- Modular client session handling using `handle_client()`.
- TCP byte-stream reception and echo response.
- Orderly client disconnection detection.
- Client session error isolation.
- Socket resource management and file descriptor cleanup.

### TCP Client

- Native TCP client implementation in C.
- Connection establishment using `connect()`.
- IPv4 destination address conversion using `inet_pton()`.
- Automatic client-side ephemeral port allocation.
- Interactive user input using `fgets()`.
- Multiple request-response exchanges over a persistent TCP connection.
- Bounded input-buffer management.
- Oversized input detection and rejection.
- Recovery after invalid input.
- Empty line and end-of-file handling.
- Byte-level echo response validation using `memcmp()`.
- Connection failure and incomplete-response handling.

### Reusable Socket Utilities

- Shared `send_all()` and `recv_exact()` APIs.
- Partial-send and partial-receive handling.
- Pointer arithmetic and byte-count tracking.
- Interrupted system call recovery using `EINTR`.
- SIGPIPE suppression using `MSG_NOSIGNAL`.
- Zero-progress send detection.
- Premature EOF detection.
- Error propagation using return values and `errno`.
- Explicit socket ownership responsibilities.
- Separation of application logic from socket communication utilities.

### Linux System Programming

- Socket inspection using `ss`.
- Process file descriptor inspection using the `/proc` filesystem.
- TCP connection queue observation.
- File descriptor allocation, reuse and cleanup.
- TCP byte-stream behaviour analysis.
- Hexadecimal data inspection using `xxd`.
- Byte-level data integrity verification using `cmp`.
- Automated compilation using GNU Make.

## Project Architecture

```text
                  Interactive TCP Client
                       (client.c)
                            |
                     TCP/IP Connection
                            |
                       TCP Server
                       (server.c)
                            |
                     Client Session
                     handle_client()

          Shared Socket Communication Utilities
                    socket_utils.c
                    socket_utils.h
                  /                \
             send_all()         recv_exact()
```

The server manages listening sockets, client connections and client sessions.

The client manages user input, request transmission, response reception and echo validation.

The shared socket utility module encapsulates reusable data transfer logic. Socket ownership and resource cleanup remain the responsibility of the calling application.

## Project Structure

```text
linux-network-device-manager/
├── include/
│   └── socket_utils.h
├── src/
│   ├── server.c
│   ├── client.c
│   └── socket_utils.c
├── Makefile
├── README.md
└── .gitignore
```

## Technologies

- C
- Linux
- POSIX Socket APIs
- TCP/IP
- GCC
- GNU Make
- Git
- Netcat
- Python 3 (test input generation)
- Linux debugging and inspection utilities

## Build

```bash
make
```

The Makefile builds two executables:

- `server` — Persistent TCP echo server.
- `client` — Interactive TCP client with echo response validation.

Both applications link against the shared socket utility module.

Compiler flags:

```text
-Wall -Wextra -Werror -g
```

The Makefile supports incremental compilation and tracks shared header dependencies.

## Run the Server

```bash
./server
```

The server listens on `127.0.0.1:8080`.

It handles one active client session at a time and returns to accepting new connections after the current client disconnects.

## Run the TCP Client

Start the server in one terminal:

```bash
./server
```

Open another terminal and run:

```bash
./client
```

The client establishes a persistent TCP connection and allows multiple messages to be transmitted interactively.

Example client output:

```text
Client socket FD: 3
Connecting to 127.0.0.1:8080...
Connected to server successfully
Enter messages to send to the server.
Press Ctrl+D to disconnect.

Enter message: Hello server
Sent 13 bytes to server
Received 13 bytes from server
Server response: Hello server
Echo validation successful

Enter message: LIST_INTERFACES
Sent 16 bytes to server
Received 16 bytes from server
Server response: LIST_INTERFACES
Echo validation successful

Enter message:
End of input detected
Client stopped
```

Press Ctrl+D at an empty input prompt to terminate the client session normally.

Network management commands are currently echoed as text. Actual command processing will be implemented in a subsequent development milestone.

## Socket Utility APIs

### send_all()

```c
int send_all(int fd, const void *buffer, size_t len);
```

Attempts to transmit exactly `len` bytes through a connected socket.

Handles partial sends, interrupted system calls and zero-progress send conditions.

### recv_exact()

```c
int recv_exact(int fd, void *buffer, size_t len);
```

Attempts to receive exactly `len` bytes from a connected socket.

Handles partial receives, interrupted system calls and premature end-of-stream conditions.

Both functions return:

- `0` on success.
- `-1` on failure, with `errno` set.

These utilities are intended for blocking sockets. The caller must provide a sufficiently sized buffer and remains responsible for closing the socket.

A failed operation may have transferred some bytes before returning an error.

## Manual Functional Testing

Start the server before running the following tests unless otherwise specified.

### Multiple Messages per Connection

Run the interactive client:

```bash
./client
```

Enter several messages without disconnecting.

Verify that each response matches the original message and that the server maintains the same client session.

### Sequential Client Connections

```bash
for i in 1 2 3 4 5
do
    printf 'Client session %s\n' "$i" | ./client || break
done
```

The server should accept successive client connections without requiring a restart.

### Large Payload and Data Integrity

Generate a 2000-byte test payload:

```bash
python3 -c 'print("A" * 2000, end="")' > /tmp/tcp_input.txt
```

Transmit the payload using Netcat:

```bash
nc -N 127.0.0.1 8080 < /tmp/tcp_input.txt > /tmp/tcp_output.txt
```

Verify the transmitted and received byte counts:

```bash
wc -c /tmp/tcp_input.txt /tmp/tcp_output.txt
```

Compare the files:

```bash
cmp /tmp/tcp_input.txt /tmp/tcp_output.txt
echo $?
```

An exit status of `0` confirms that both files are identical.

The 2000-byte payload was successfully received and echoed across multiple server receive operations.

### Maximum Valid Input

```bash
python3 -c 'print("A" * 1022)' | ./client
```

Expected result:

- 1023 bytes transmitted, including the newline.
- 1023 bytes received.
- Successful echo validation.

### Oversized Input and Recovery

```bash
python3 -c 'print("B" * 1500); print("Recovery successful")' | ./client
```

Expected result:

- Oversized input rejected.
- Remaining oversized input discarded.
- Subsequent valid input transmitted successfully.
- Successful echo validation.

### Input Without a Trailing Newline

```bash
printf 'Hello without newline' | ./client
```

Expected result:

- 21 bytes transmitted and received.
- Successful echo validation.
- Normal client termination after EOF.

### Connection Failure

Stop the server and run:

```bash
./client
echo $?
```

If no application is listening on port 8080, the client reports a connection refusal and terminates with exit status `1`.

### Connect Using Netcat

```bash
nc -v 127.0.0.1 8080
```

Enter multiple messages to verify persistent echo communication.

Press Ctrl+C to disconnect. The server should release the connected socket and return to waiting for another client.

## TCP Byte-Stream Experiments

TCP provides an ordered byte stream but does not preserve application-level message boundaries.

The following experiments demonstrate why application-level message framing is required.

### Combined Commands

```bash
printf 'LIST_INTERFACES\nGET_CONFIG eth0\nSET_MTU eth0 9000\n' | nc -N 127.0.0.1 8080
```

Observed result:

```text
Received 50 bytes
Client message: LIST_INTERFACES
GET_CONFIG eth0
SET_MTU eth0 9000

Echoed 50 bytes to client
```

Three logical commands were received in a single `recv()` operation during testing.

### Fragmented Command

```bash
{
    printf 'LIST_INTER'
    sleep 2
    printf 'FACES\n'
} | nc -N 127.0.0.1 8080 > /tmp/framing_output.txt
```

Observed server receive sizes:

```text
Received 10 bytes
Received 6 bytes
```

A single logical command was received across two separate `recv()` operations.

Verify the echoed data:

```bash
wc -c /tmp/framing_output.txt
xxd /tmp/framing_output.txt
```

Observed hexadecimal output:

```text
00000000: 4c49 5354 5f49 4e54 4552 4641 4345 530a
```

Perform a byte-level comparison:

```bash
printf 'LIST_INTERFACES\n' > /tmp/framing_expected.txt
cmp /tmp/framing_expected.txt /tmp/framing_output.txt
echo $?
```

The comparison completed successfully with exit status `0`.

These experiments demonstrate that application messages may be combined or fragmented across socket receive operations. Actual receive sizes are not guaranteed and may vary between executions.

Newline-delimited application message framing is planned for the next development phase.

## Linux Socket Inspection

### Listening Sockets

```bash
ss -ltnp 'sport = :8080'
```

### Established Connections

```bash
ss -tnp '( sport = :8080 or dport = :8080 )'
```

### Server File Descriptors

```bash
ls -l /proc/$(pgrep -x server)/fd
```

### Client File Descriptors

```bash
ls -l /proc/$(pgrep -x client)/fd
```

Run these commands while a single instance of the relevant application is running.

During testing, the server maintained a listening socket and a separate connected socket for the active client.

After client disconnection, the connected socket was released while the listening socket remained available.

Additional TCP connections were observed entering the pending connection queue while the server was processing an existing client session.

## Validation Summary

| Functional test | Result |
|---|---|
| Clean compilation with strict compiler flags | Passed |
| Incremental compilation | Passed |
| Persistent TCP communication | Passed |
| Multiple messages per connection | Passed |
| Sequential client connections | Passed |
| Pending connection queue observation | Passed |
| File descriptor cleanup inspection | Passed |
| Shared socket utility integration | Passed |
| 2000-byte payload transfer | Passed |
| Byte-level data integrity comparison | Passed |
| Interactive client communication | Passed |
| Empty line handling | Passed |
| Maximum valid input boundary | Passed |
| Oversized input rejection | Passed |
| Recovery after oversized input | Passed |
| Input without trailing newline | Passed |
| Normal client disconnection | Passed |
| Connection refusal handling | Passed |
| Combined TCP message experiment | Passed |
| Fragmented TCP message experiment | Passed |

These results represent manual functional validation. Dedicated automated tests and sanitizer validation are planned.

## Development Roadmap

- [x] TCP socket creation, binding and listening
- [x] Client connection acceptance
- [x] Linux socket and file descriptor inspection
- [x] TCP data exchange using send() and recv()
- [x] TCP client implementation in C
- [x] Persistent TCP communication
- [x] Sequential client handling
- [x] Reusable socket communication utilities
- [x] Interactive TCP client
- [x] Defensive input validation
- [x] TCP byte-stream and message boundary experiments
- [ ] Application-level message framing
- [ ] Network management command protocol
- [ ] Multithreaded client handling
- [ ] Thread synchronization
- [ ] Network configuration parser integration
- [ ] Thread-safe device configuration management
- [ ] Linux system statistics monitoring
- [ ] Socket timeouts and graceful server shutdown
- [ ] Non-blocking I/O and epoll
- [ ] Automated tests and sanitizer validation
- [ ] Docker and CI integration

## Clean Build Artifacts

```bash
make clean
```

## Current Limitations

- The server processes one active client session at a time.
- Additional connections may remain queued until the active session ends.
- Socket communication is blocking and does not currently implement timeouts.
- The server echoes incoming bytes without application-level command processing.
- Application message framing has not yet been implemented.
- The interactive client is intended for text input without embedded null bytes.
- Newline-terminated input is limited to 1022 input bytes plus the newline.
- Dedicated partial-send, interrupted-I/O and premature EOF tests remain pending.
- Graceful server shutdown and automated regression testing are planned.

## Project Status

Under active development.

The current milestone completes the foundational TCP client-server implementation, including persistent sessions, sequential client handling, reusable socket communication APIs, interactive client input and defensive input validation.

The implementation has been manually validated using native C applications, Netcat, Linux socket inspection tools and byte-level data comparisons.

The next development phase will introduce application-level message framing and a custom network device management command protocol, followed by multithreaded client handling and shared configuration management.
