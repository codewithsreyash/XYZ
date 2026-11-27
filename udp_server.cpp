#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;
#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    SOCKET serverSocket;
    struct sockaddr_in server, client;
    int clientSize = sizeof(client);
    char buffer[1024] = {0};

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed: " << WSAGetLastError() << endl;
        return 1;
    }

    // Create UDP socket
    serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (serverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(6000);

    if (bind(serverSocket, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Bind failed: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }
    cout << "UDP Server waiting for message..." << endl;

    // Receive datagram (also learns the client's address)
    int bytes = recvfrom(serverSocket, buffer, sizeof(buffer) - 1, 0,
                         (struct sockaddr*)&client, &clientSize);
    if (bytes > 0) {
        buffer[bytes] = '\0';
        cout << "Client: " << buffer << endl;
    }

    // Reply to whoever sent the datagram
    string reply = "Hello Client! UDP message received.";
    sendto(serverSocket, reply.c_str(), (int)reply.length(), 0,
           (struct sockaddr*)&client, clientSize);
    cout << "Reply sent to client." << endl;

    closesocket(serverSocket);
    WSACleanup();
    system("pause");
    return 0;
}
