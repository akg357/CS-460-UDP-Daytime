#include "server.h"


int main()
{
    int server_socket;

    struct sockaddr_in server_address;

    struct sockaddr_in client_address;

    socklen_t client_length;

    char buffer[BUFFER_SIZE];

    time_t current_time;


    // create UDP socket
    server_socket = socket(AF_INET, SOCK_DGRAM, 0);

    if (server_socket == -1)
    {
        perror("Error creating socket ");

        exit(EXIT_FAILURE);
    }


    // set up server address

    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;


    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    server_address.sin_port = htons(PORT);


    // bind socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_address,
             sizeof(server_address)) == -1)
    {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }


    printf(" UDP Daytime server is running on port %d\n", PORT);


    while (1)
    {
        client_length = sizeof(client_address);

        // wait for empty packet from client
        if (recvfrom(server_socket, buffer, sizeof(buffer), 0,
                     (struct sockaddr *)&client_address,
                     &client_length) == -1)
        {
            perror("error receiving packet");
            continue;
        }

        printf("Received request from client\n");


        // get current time
        current_time = time(NULL);

        strftime(buffer, sizeof(buffer), "%d %b %Y %H:%M:%S %Z",

                 localtime(&current_time));


        // send time back to client

        if (sendto(server_socket, buffer, strlen(buffer) + 1, 0,

                   (struct sockaddr *)&client_address,
                   
                   client_length) == -1)
        {
            perror("Error sending time");
            continue;
        }

        printf("Sent time to client\n");
    }


    close(server_socket);

    return 0;
}
