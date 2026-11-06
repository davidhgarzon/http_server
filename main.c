#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <err.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT 8080

int acceptConnection(int sfd, struct sockaddr *peerAddress, socklen_t *peerAddressSize);
ssize_t readingInput(int cfd);
ssize_t writeOutput(int cfd);

int main(void){
    // Create the variables for server and client socket w
    int sfd;
    socklen_t serverAddressSize, peerAddressSize;
    struct sockaddr_in addr, peerAddress;

    sfd = socket(AF_INET, SOCK_STREAM, 0);
    serverAddressSize = sizeof(addr);
    peerAddressSize = sizeof(peerAddress);

    if (sfd == -1)
        err(EXIT_FAILURE, "failed to create server socket");

    // Creating the IPv4 information so that it is bound to the server socket.
    memset(&addr, 0, serverAddressSize);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if(setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) == -1)
        err(EXIT_FAILURE, "failed to set socket options");

    if (bind(sfd, (struct sockaddr *)&addr, serverAddressSize))
        err(EXIT_FAILURE, "failed to bind the socket");

    if(listen(sfd, SOMAXCONN) == -1)
        err(EXIT_FAILURE, "failed to listen on the socket");

    printf("Listening on 127.0.0.1:%d\n", PORT);
    fflush(stdout);

    // Accept then deal with the incoming connection
    int result = acceptConnection(sfd, (struct sockaddr *)&peerAddress, &peerAddressSize);
    return result;
}

int acceptConnection(int sfd, struct sockaddr *peerAddress, socklen_t *peerAddressSize){
    for(;;){
        *peerAddressSize = sizeof(struct sockaddr_in);
        int cfd = accept(sfd, peerAddress, peerAddressSize);

        if (cfd == -1){
            warn("failed to accept incoming connection");
            continue;
        }

        ssize_t recInfoSize = readingInput(cfd);

        if(recInfoSize == -1){
            warn("failed to receive data from the client");
        }
        else if(recInfoSize == 0){
            warnx("peer has performed an orderly shutdown");
        } else{
            ssize_t numOfBytesSent = writeOutput(cfd);

            if(numOfBytesSent == -1)
                warn("failed to send data to the client");
        }
            
        // Close the connection with the client
        if(close(cfd) == -1)
            warn("failed to close the client socket");
    }
}

ssize_t readingInput(int cfd){
    char buffer[4096];
    int bufferSize = sizeof(buffer);
    
    return recv(cfd, buffer, bufferSize - 1, 0);
}

ssize_t writeOutput(int cfd){
    char response[256];
    const char *body = "Hello World\n";
    int len = snprintf(response, sizeof(response),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s", strlen(body), body);
    return send(cfd, response, len, MSG_NOSIGNAL);
}