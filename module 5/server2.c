#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>

int main(int argc, char const* arg[])
{
    // create server socket 
    int serverSocketID = socket(AF_INET, SOCK_STREAM, 0);

    // string store data to be sent to client 
    char serverMsg[255] = "Server -> Client: Hello Client";

    // define server address
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9001);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // bind socket to the specified port and IP 
    bind(serverSocketID, (struct sockaddr *)&serverAddr, sizeof(serverAddr));

    printf("Listening for Connections\n");
    // listen for connections 
    // second parameter that this server will keep a backlog of 1 request 
    listen(serverSocketID, 1);

    // set infinite loop for server to accept connections from clients
    while(1) {
        printf("Waiting for next request from Client\n");
        // define variable to hold client socket
        int clientSocket = accept(serverSocketID, NULL, NULL);

        // send a response to client 
        send(clientSocket, serverMsg, sizeof(serverMsg), 0);

        printf("Responded to client request!\n");
    }

    return 0;

}
