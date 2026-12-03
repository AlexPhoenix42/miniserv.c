
---

# TCP Chat Server

A lightweight TCP chat server written in **C** using Berkeley sockets and `select()` to handle multiple clients simultaneously.

The server allows multiple clients to connect to a single server instance, exchange messages, and receive notifications when other clients join or leave.

## Features

- **Multiple client support** — Handles up to 1024 file descriptors.
- **Non-blocking I/O multiplexing** — Uses `select()` to monitor multiple client connections without requiring multiple threads or processes.
- **Real-time message broadcasting** — Messages sent by a client are forwarded to every other connected client.
- **Client identification** — Each client receives a unique ID upon connecting.
- **Connection notifications** — Broadcasts notifications whenever a client joins or disconnects.
- **Message buffering** — Handles incoming data in chunks and preserves incomplete messages until a newline character (`\n`) is received.

## How It Works

The server uses TCP sockets (`AF_INET`, `SOCK_STREAM`) to establish client connections.

The main event loop relies on the `select()` system call to monitor the server socket and all connected client sockets.

The workflow is as follows:

1. The server creates a TCP socket.
2. It binds the socket to `127.0.0.1` and the port provided as a command-line argument.
3. It starts listening for incoming connections.
4. `select()` monitors all active file descriptors.
5. When a new connection arrives, the server accepts the client and assigns it a unique ID.
6. When a client sends data, the server buffers it until complete lines are received.
7. Complete messages are broadcast to all other connected clients.
8. When a client disconnects, the server notifies everyone else.

## Requirements

- Linux or a Unix-like operating system.
- GCC or another C compiler.
- Standard POSIX socket APIs.

## Compilation

Compile the source file using:

```bash
gcc -Wall -Wextra -Werror server.c -o server
```

## Usage

Run the server by providing a port number:

```bash
./server <port>
```

For example:

```bash
./server 8080
```

The server will start listening for incoming connections on:

```text
127.0.0.1:8080
```

## Connecting to the Server

You can connect to the server using `netcat` (`nc`) from multiple terminal windows:

```bash
nc 127.0.0.1 8080
```

Open additional terminals and run the same command to simulate multiple clients.

### Example

If two clients connect, the server broadcasts connection notifications:

```text
server: client 0 just arrived
server: client 1 just arrived
```

When client 0 sends:

```text
Hello everyone!
```

Client 1 receives:

```text
client 0: Hello everyone!
```

When a client disconnects, the remaining clients receive a notification:

```text
server: client 0 just left
```

## Technical Concepts

This project demonstrates several fundamental concepts of network programming in C:

| Concept | Description |
|---|---|
| TCP sockets | Reliable, connection-oriented communication |
| `socket()` | Creates the server socket |
| `bind()` | Associates the socket with an IP address and port |
| `listen()` | Enables the socket to accept incoming connections |
| `accept()` | Accepts new client connections |
| `recv()` | Receives data from connected clients |
| `send()` | Sends data to connected clients |
| `select()` | Monitors multiple file descriptors |
| `fd_set` | Maintains sets of monitored file descriptors |
| `FD_SET()` | Adds a file descriptor to a set |
| `FD_CLR()` | Removes a file descriptor from a set |
| `FD_ISSET()` | Checks whether a descriptor is ready |

## Limitations

This is a minimal implementation intended as a networking exercise.

Some limitations to be aware of:

- The server binds exclusively to the loopback address (`127.0.0.1`).
- The implementation uses fixed-size client buffers.
- There is no authentication or encryption.
- Send operations are not queued or retried when a socket cannot accept all data immediately.
- The implementation does not explicitly handle partial writes.
- The maximum number of monitored file descriptors is constrained by `MAX_CLIENTS` and the system's `FD_SETSIZE`.
- The server does not implement graceful shutdown handling.

## Project Structure

```text
.
├── server.c
└── README.md
```

## License

This project is available for educational and personal use. Feel free to explore, learn from, and adapt the code.

---

**Built with C and POSIX sockets.**

---

