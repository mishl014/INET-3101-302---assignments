#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 9001
#define MAX_CONTENT 2048
#define MAX_FILENAME 255

volatile sig_atomic_t keep_running = 1;
int serverSocketID = -1;

void handle_signal(int sig)
{
    (void)sig;
    keep_running = 0;
    if (serverSocketID != -1) {
        close(serverSocketID);
        serverSocketID = -1;
    }
}

int is_valid_filename(const char *name)
{
    if (name[0] == '\0')
        return 0;
    if (strstr(name, "..") != NULL)
        return 0;
    if (strchr(name, '/') != NULL || strchr(name, '\\') != NULL)
        return 0;
    return 1;
}

int main(void)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_signal;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    serverSocketID = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocketID == -1) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(serverSocketID, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocketID, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("bind");
        close(serverSocketID);
        return 1;
    }

    if (listen(serverSocketID, 5) == -1) {
        perror("listen");
        close(serverSocketID);
        return 1;
    }

    printf("Server listening on port %d (Ctrl+C to stop)...\n", PORT);

    while (keep_running) {
        int clientSocket = accept(serverSocketID, NULL, NULL);
        if (clientSocket == -1) {
            if (!keep_running)
                break;
            perror("accept");
            continue;
        }

        char filename[MAX_FILENAME + 1];
        ssize_t bytesRead = recv(clientSocket, filename, MAX_FILENAME, 0);
        if (bytesRead <= 0) {
            close(clientSocket);
            continue;
        }
        filename[bytesRead] = '\0';
        filename[strcspn(filename, "\r\n")] = '\0';

        printf("Client requested: '%s'\n", filename);

        char response[MAX_CONTENT + 128];

        if (!is_valid_filename(filename)) {
            snprintf(response, sizeof(response), "ERROR: Invalid file name.\n");
        } else {
            FILE *fp = fopen(filename, "r");
            if (fp == NULL) {
                snprintf(response, sizeof(response), "ERROR: File not found.\n");
            } else {
                char buffer[MAX_CONTENT + 1];
                size_t nread = fread(buffer, 1, MAX_CONTENT, fp);
                int extra = fgetc(fp);
                fclose(fp);

                if (extra != EOF) {
                    snprintf(response, sizeof(response),
                             "ERROR: File size exceeds the %d-character limit.\n",
                             MAX_CONTENT);
                } else {
                    buffer[nread] = '\0';
                    snprintf(response, sizeof(response), "%s", buffer);
                }
            }
        }

        send(clientSocket, response, strlen(response), 0);
        close(clientSocket);
        printf("Response sent.\n");
    }

    printf("\nServer shutting down gracefully.\n");
    if (serverSocketID != -1)
        close(serverSocketID);

    return 0;
}
