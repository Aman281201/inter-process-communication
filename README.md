# Inter-Process Communication in C

Three classical IPC mechanisms on Linux, implemented side-by-side in C so the APIs can be compared head to head: **Unix Domain Sockets**, **FIFO (named pipes)**, and **System V Message Queues**.

## The Shared Protocol

Every implementation solves the same toy problem:

1. The **sender** generates 50 random 10-character strings.
2. It pushes them to the **receiver** in batches of 5.
3. The receiver prints each batch and replies with the highest index it has received.
4. The sender uses that index to advance and send the next batch.
5. The loop continues until all 50 strings have been delivered.

## Methods Compared

| Method | Directory | Key API | Transport |
|--------|-----------|---------|-----------|
| Unix Domain Socket | [`unix-socket/`](./unix-socket) | `socket` / `bind` / `listen` / `accept` / `connect` | `AF_UNIX` `SOCK_SEQPACKET` socket file |
| FIFO (Named Pipe) | [`fifo-pipe/`](./fifo-pipe) | `mkfifo` / `open` / `read` / `write` | Filesystem FIFO |
| Message Queue | [`message-queue/`](./message-queue) | `ftok` / `msgget` / `msgsnd` / `msgrcv` | System V message queue |

## Building

From the project root:

```bash
make
```

This produces six binaries — one sender and one receiver per method.

## Running

Open two terminals and start the receiver and sender for the method you want:

```bash
# Unix Domain Socket
./s2 & ./s1

# FIFO Pipe
./f2 & ./f1

# Message Queue
./m2 & ./m1
```

## Project Structure

```
inter-process-communication/
├── Makefile
├── unix-socket/
│   ├── client.c       # Sender (P1)
│   └── server.c       # Receiver (P2)
├── fifo-pipe/
│   ├── sender.c       # P1
│   └── receiver.c     # P2
└── message-queue/
    ├── sender.c       # P1
    └── receiver.c     # P2
```

## Implementation Notes

- **Socket** uses a single connection for bidirectional traffic; the server's reply carries the cumulative batch count as a single byte.
- **FIFO** reopens the pipe in alternating read/write modes between the two processes, using the file as a blocking rendezvous point.
- **Message Queue** uses *two* queues — one per direction — so sender and receiver can exchange richer structs (`mesg_text[5][11]`, `indexes[5]`, `max`) without mixing up channels.
