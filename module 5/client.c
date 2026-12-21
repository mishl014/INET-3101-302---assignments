#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 9001
#define MAX_CONTENT 2048
#define MAX_FILENAME 255

int main(void)
{
    char filename[MAX_FILENAME + 1];
    printf("Enter filename to request: ");
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }
    filename[strcspn(filename, "\r\n")] = '\0';

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1) {
        printf("Error: Could not connect to the server.\n");
        close(sock);
        return 1;
    }

    send(sock, filename, strlen(filename), 0);

    char response[MAX_CONTENT + 128];
    ssize_t total = 0;
    ssize_t n;
    while ((n = recv(sock, response + total, sizeof(response) - 1 - total, 0)) > 0) {
        total += n;
        if (total >= (ssize_t)sizeof(response) - 1)
            break;
    }
    response[total] = '\0';

    printf("\n--- Server Response ---\n%s\n", response);

    close(sock);
    return 0;
}
