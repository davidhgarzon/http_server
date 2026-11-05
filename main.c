#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <err.h>
#include <stdlib.h>
#include <unistd.h>


#define _GNU_SOURCE
#define PORT 8080

int main(void){
    // Create the variables for server and client socket w
    int sfd, cfd;
    socklen_t serverAddressSize, peerAddressSize;
    struct sockaddr_in addr, peerAddress;

    sfd = socket(AF_INET, SOCK_STREAM, 0);
    serverAddressSize = sizeof(addr);

    if (sfd == -1)
        err(EXIT_FAILURE, "socket");

    // Creating the IPv4 information so that it is bound to the server socket.
    memset(&addr, 0, serverAddressSize);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(sfd, (struct sockaddr *)&addr, serverAddressSize))
        err(EXIT_FAILURE, "bind");

    if(listen(sfd, SOMAXCONN) == -1)
        err(EXIT_FAILURE, "listen");

    // Accepting incoming client connection
    peerAddressSize = sizeof(peerAddress);
    cfd = accept(sfd, (struct sockaddr *) &peerAddress, &peerAddressSize);

    if (cfd == -1)
        err(EXIT_FAILURE, "accept");

    // Deal with the incoming connection

    char buffer[4096];
    int bufferSize = sizeof(buffer);
    memset(buffer, 0, bufferSize);
    u_int32_t recInfoSize = recv(cfd, &buffer, bufferSize - 1, 0);

    if(recInfoSize == -1)
        err(EXIT_FAILURE, "received");

    for(int i = 0; i < recInfoSize; i++){
        printf("%c", buffer[i]);
    }

    char helloWorld[] = "Hello World\n";
    u_int32_t numOfBytesSent = send(cfd, &helloWorld, sizeof(helloWorld), 0);

    if(numOfBytesSent == -1)
        err(EXIT_FAILURE, "read");

    for(int i = 0; i < recInfoSize; i++){
        printf("%c", buffer[i]);
    }

    // Close the connection with the client

    if(close(cfd) == 1)
        err(EXIT_FAILURE, "close");

    return 0;
}
