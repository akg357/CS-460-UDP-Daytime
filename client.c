#include "client.h"


int main()
{
    int client_socket;

    struct sockaddr_in server_address;

    struct sockaddr_in sender_address;

    socklen_t sender_length;

    char buffer[BUFFER_SIZE];


    // create the UDP Socket
    client_socket =  socket(AF_INET, SOCK_DGRAM, 0);

    if(client_socket == -1 )
    {
        perror("Error creating socket");

        exit(EXIT_FAILURE);
    }


    // set up the server address
    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;


    server_address.sin_port = htons(PORT);


    // set the IP address of the server
    if(inet_pton(AF_INET, SERVER_ADDR, &server_address.sin_addr) != 1)

    {
        fprintf(stderr, "Error with server address\n");

        exit(EXIT_FAILURE);
    }


    // send an empty packet to the server
    if(sendto(client_socket, "", 0, 0,

              (struct sockaddr *)&server_address,

              sizeof(server_address))  == -1)
    {
        perror(" error sending packet");
        exit(EXIT_FAILURE);
    }

    printf("request sent to server\n");


    // wait until i get a packet from the right server
    while(1)
    {
        sender_length = sizeof(sender_address);

        // get packet
        int bytes_received = recvfrom(client_socket, buffer,

                                      sizeof(buffer) - 1, 0,

                                      (struct sockaddr *)&sender_address,

                                      &sender_length);

        if(bytes_received == -1)
        {
            perror("Error receiving packet");
            exit(EXIT_FAILURE);
        }


        // check if it came from the server i contacted
        if(sender_address.sin_addr.s_addr != server_address.sin_addr.s_addr)
        {
            printf("Wrong server, ignoring packet\n");
            continue;
        }


        // end the string
        buffer[bytes_received] = '\0';

        // print the time
        printf("Time from server: %s\n", buffer);

        break;
    }


    // close socket
    close(client_socket);

    return 0;
}
