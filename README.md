# UDP Daytime Client and Server

A UDP client and server in C. The client sends an empty packet, the server replies with the current time, and the client ignores replies from any other IP address. Built for CS 460 (Computer Networks) at NAU.

## Run

```bash
# set SERVER_ADDR in client.h to your server's IP first
gcc server.c -o server
gcc client.c -o client
./server   # listens on port 6735
./client
```

## Demo

[Watch the video demo](https://www.youtube.com/watch?v=kpiNnRhqh7A)

## Team

Aron Gebrezghr, Abel Gebrezghr
