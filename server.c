// Basic udp server that creates a socket, binds it to a port, listens for incoming messages from clients, and sends back responses

#include <stdio.h> // Std I/O library with prinf and perrror
#include <stdlib.h> // Std library with exit and EXIT_FAILURE
#include <string.h> // String manipulation functions like memset, strlen
#include <unistd.h> // POSIX API for close()
#include <arpa/inet.h> // For sockaddr_in and inet_ntoa and socket apis

#define PORT 5501// Define the port no. for the server
#define BUFFER_SIZE 1024 // Define the buffer size for receiving data

int main() {
    int sockfd; // socket file descriptor
    struct sockaddr_in server_addr, client_addr; // server and client address structures
    char buffer[BUFFER_SIZE]; // buffer to hold incoming messages
    socklen_t addr_len; // to store len of address structure
    // step 1: create a udp socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0); // AF_INET for IPv4, SOCK_DGRAM for UDP, 0 for default protocol

    if (sockfd < 0) {
        perror("socket creation failed"); // print error message if socket creation fails
        exit(EXIT_FAILURE); // exit with failure status
    }

    // step 2: init the server address structure
    memset(&server_addr, 0, sizeof(server_addr)); // zero out the server address for mem allocation
    server_addr.sin_family = AF_INET; // set address family to IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // bind to all available network interfaces

    server_addr.sin_port = htons(PORT); // host to network in short - set the port no., converting to network byte order (Big endian reqd by networking stds)

    // step 3: bind the socket to the specified port

    // bind() associates the socket with (IP, port) to recv msgs

    if(bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed"); // print error message if bind fails
        close(sockfd); // close the socket before exiting
        exit(EXIT_FAILURE); // exit with failure status
    }

    printf("UDP server is up and listening on port %d\n", PORT);

    // step 4: recv and respond to client msg in infinite loop

    // as udp connectionlesss, each recvfrom() call is independent

    while(1) {
        addr_len = sizeof(client_addr); // length of client address structure
        int n = recvfrom(sockfd, buffer, BUFFER_SIZE, MSG_WAITALL, (struct sockaddr *)&client_addr, &addr_len); // receive message from client

        if (n < 0) {
            perror("recvfrom failed"); // print error message if recvfrom fails
            continue; // skip to next iteration to keep server running & not terminate on recv error 
        }

        buffer[n] = '\0'; // null terminate the received message

        // Extract clent info
        char *client_ip = inet_ntoa(client_addr.sin_addr); // convert client IP to string
        int client_port = ntohs(client_addr.sin_port); // convert client port to host byte order
        printf("Received message from %s:%d: %s\n", client_ip, client_port, buffer); // print received message and client info

        char *response = "Message received \n"; // response message to send back to client

        // sendto() sends a message to the specified client address
        if (sendto(sockfd, response, strlen(response), MSG_CONFIRM, (const struct sockaddr *)&client_addr, addr_len) < 0) {
            perror("sendto failed"); // print error message if sendto fails
        }
    }
    // step 5: close the socket (unreachable code in this infinite loop, but good practice to include for cleanup)
    close(sockfd); // close the socket before exiting
    return 0; // return success status
}

// use nc -u <server_ip> <port> to send udp messages to the server and see the responses in the terminal where the server is running