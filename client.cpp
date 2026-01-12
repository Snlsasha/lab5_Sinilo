#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {AF_INET, htons(54000)};
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    // Наше "складне" повідомлення у форматі JSON
    string jsonMsg = "{\"user\":\"Leva\", \"lab\":5, \"msg\":\"Hello!\"}";
    send(sock, jsonMsg.c_str(), jsonMsg.length(), 0);

    char buf[1024];
    int bytes = recv(sock, buf, sizeof(buf), 0);
    if (bytes > 0) {
        buf[bytes] = '\0';
        cout << "[Client] Сервер відповів: " << buf << endl;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}