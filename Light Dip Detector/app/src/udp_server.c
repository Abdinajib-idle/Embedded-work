#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define UDP_PORT 8888  

int sockfd; // Socket file descriptor

void udp_server_init(void) {
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Fill server information
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Any incoming interface
    server_addr.sin_port = htons(UDP_PORT); // Server port

    // Bind the socket with the server address
    if (bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    printf("UDP server initialized and listening on port %d\n", UDP_PORT);
}

void udp_server_listen(void) {
    struct sockaddr_in client_addr;
    char buffer[1024]; // Adjust buffer size as needed
    unsigned int len = sizeof(client_addr); // Length of client address

    while (1) {
        int n = recvfrom(sockfd, (char *)buffer, 1024, MSG_WAITALL, (struct sockaddr *)&client_addr, &len);
        buffer[n] = '\0'; // Null terminate string

        printf("Received: %s\n", buffer);

        // Example: send back a response - adjust as needed
        const char *ack = "ACK from server";
        sendto(sockfd, ack, strlen(ack), MSG_CONFIRM, (const struct sockaddr *)&client_addr, len);

        // Implement your handling of received data here
    }
}