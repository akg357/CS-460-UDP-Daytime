#ifndef CLIENT_H
#define CLIENT_H

#include <stdio.h>
#include <unistd.h>

#include <stdlib.h>
#include <string.h>


#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// address of our Ubuntu server
#define SERVER_ADDR "172.233.157.24"

// port used by the server
#define PORT 6735




// size of the message
#define BUFFER_SIZE 100


#endif

