
# Linux Network Device Manager

A Linux-based network device management application developed in C using POSIX sockets, TCP/IP networking and Linux system programming.

## Project Overview

This project aims to implement a multithreaded TCP client-server application for managing simulated network device configurations. It demonstrates practical concepts in network programming, concurrent software design, resource management and Linux system programming.

## Current Features

- IPv4 TCP socket creation using POSIX socket APIs.
- Socket binding and listening on the loopback interface.
- Client connection handling using `accept()`.
- Socket configuration using `SO_REUSEADDR`.
- Client IP address and port identification.
- Host and network byte-order conversion.
- Socket error handling and resource cleanup.
- Linux socket inspection using `ss` and the `/proc` filesystem.
- Automated compilation using GNU Make.
- TCP data reception using `recv()`.
- TCP echo response using `send()`.
- Partial-send handling using pointer arithmetic and byte-count tracking.
- Interrupted system call handling using `EINTR`.
- SIGPIPE suppression using `MSG_NOSIGNAL`.
- Safe receive-buffer management and null termination.
- Orderly client disconnection detection.
- Manual TCP echo and disconnection testing using Netcat.

## Technologies

- C
- Linux
- POSIX Socket APIs
- TCP/IP
- GCC
- GNU Make
- Git

## Build

```bash
make
```

## Run the Server

```bash
./server
```

The server listens on `127.0.0.1:8080`.

## Connect Using Netcat

Open a separate terminal:

```bash
nc -v 127.0.0.1 8080
```

Type `Hello server` and press Enter. The server receives and echoes the data before closing the connection.

To test client disconnection, restart the server, reconnect using Netcat and press Ctrl+C without sending any data.

## Linux Socket Inspection

Inspect listening TCP sockets:

```bash
ss -ltnp 'sport = :8080'
```

Inspect established TCP connections:

```bash
ss -tnp '( sport = :8080 or dport = :8080 )'
```

Inspect server file descriptors while a single server instance is running:

```bash
ls -l /proc/$(pgrep -x server)/fd
```

## Development Roadmap

- [x] TCP socket creation, binding and listening
- [x] Client connection acceptance
- [x] Linux socket and file descriptor inspection
- [x] TCP data exchange using send() and recv()
- [ ] TCP client implementation in C
- [ ] Application-level command protocol
- [ ] Message framing and robust I/O handling
- [ ] Multithreaded client handling
- [ ] Thread synchronization
- [ ] Network configuration parser integration
- [ ] Thread-safe device configuration management
- [ ] Linux system statistics monitoring
- [ ] Non-blocking I/O and epoll
- [ ] Automated tests and sanitizer validation
- [ ] Docker and CI integration

## Clean Build Artifacts

```bash
make clean
```

## Project Status

Under active development.

The current implementation supports accepting a single TCP client connection, receiving client data, echoing received bytes and detecting orderly client disconnection.

The server implements partial-send handling, interrupted system call recovery and SIGPIPE suppression.

TCP echo functionality and client disconnection handling have been manually validated using Netcat on Linux.

The current server processes one receive operation per connection. Continuous communication, application-level message framing and concurrent client handling will be introduced in subsequent development milestones.
