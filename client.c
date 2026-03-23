#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char filename[100];
    char buffer[BUFFER_SIZE] = {0};

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IP
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    // Connect
    connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    // Input filename
    printf("Enter filename: ");
    scanf("%s", filename);

    // Send filename
    send(sock, filename, strlen(filename), 0);

    printf("\nFile content received:\n");

    // Receive file content
    while (read(sock, buffer, BUFFER_SIZE) > 0) {
        printf("%s", buffer);
        memset(buffer, 0, BUFFER_SIZE);
    }

    close(sock);
    return 0;
}
