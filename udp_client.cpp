#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;
#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    SOCKET clientSocket;
    struct sockaddr_in server;
    int serverSize = sizeof(server);
    char buffer[1024] = {0};

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed: " << WSAGetLastError() << endl;
        return 1;
    }

    clientSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (clientSocket == INVALID_SOCKET) {
        cout << "Socket creation failed: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(6000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // No connect(): just send the datagram
    string message = "Hello Server!";
    sendto(clientSocket, message.c_str(), (int)message.length(), 0,
           (struct sockaddr*)&server, serverSize);
    cout << "Message sent to UDP Server." << endl;

    // Wait for reply
    int bytes = recvfrom(clientSocket, buffer, sizeof(buffer) - 1, 0,
                         (struct sockaddr*)&server, &serverSize);
    if (bytes > 0) {
        buffer[bytes] = '\0';
        cout << "Server: " << buffer << endl;
    }

    closesocket(clientSocket);
    WSACleanup();
    system("pause");
    return 0;
}
