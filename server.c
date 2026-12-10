

#include <stdio.h>
#include <winsock2.h>
#include <string.h>

int main()
{
    WSADATA wsa;
    SOCKET client;
    struct sockaddr_in server;
    char message[100];

    WSAStartup(MAKEWORD(2,2), &wsa);

    client = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        printf("Connection failed!\n");
        closesocket(client);
        WSACleanup();
        return 1;
    }

    send(client, "Hello Server!", strlen("Hello Server!"), 0);

    int bytes = recv(client, message, sizeof(message) - 1, 0);

    if (bytes > 0)
    {
        message[bytes] = '\0';
        printf("Server says: %s\n", message);
    }
    else
    {
        printf("No reply from server!\n");
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
