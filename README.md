Linux Network Device Manager

A Linux-based network device management application developed in C using POSIX sockets, TCP/IP networking and Linux system programming.

Project Overview

This project aims to implement a multithreaded TCP client-server application for managing simulated network device configurations. It demonstrates practical concepts in network programming, concurrent software design, resource management and Linux system programming.

Current Features

IPv4 TCP socket creation using POSIX socket APIs.

Socket binding and listening on the loopback interface.

Client connection handling using accept().

Socket configuration using SO_REUSEADDR.

Client IP address and port identification.

Host and network byte-order conversion.

Socket error handling and resource cleanup.

Linux socket inspection using ss and the /proc filesystem.

Automated compilation using GNU Make.

Technologies

C

Linux

POSIX Socket APIs

TCP/IP

GCC

GNU Make

Git

Build

make

Run the Server

./server

The server listens on 127.0.0.1:8080.

Connect Using Netcat

Open a separate terminal:

nc -v 127.0.0.1 8080

Linux Socket Inspection

Inspect listening TCP sockets:

ss -ltnp 'sport = :8080'

Inspect established TCP connections:

ss -tnp '( sport = :8080 or dport = :8080 )'

Inspect server file descriptors while a single server instance is running:

ls -l /proc/$(pgrep -x server)/fd

Development Roadmap

TCP socket creation, binding and listening

Client connection acceptance

Linux socket and file descriptor inspection

TCP data exchange using send() and recv()

TCP client implementation in C

Application-level command protocol

Message framing and robust I/O handling

Multithreaded client handling

Thread synchronization

Network configuration parser integration

Thread-safe device configuration management

Linux system statistics monitoring

Non-blocking I/O and epoll

Automated tests and sanitizer validation

Docker and CI integration

Clean Build Artifacts

make clean

Project Status

Under active development.

The current implementation supports accepting a single TCP client connection. Application-level data exchange and concurrent client handling will be introduced in subsequent development milestones.
