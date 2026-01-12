#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>

#pragma comment(lib, "ws2_32.lib") // Бібліотека для мережі

using namespace std;

void clientHandler(SOCKET clientSocket) {
    char buffer[1024];
    // Отримуємо дані (JSON)
    int bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';
        cout << "[Server] Отримано JSON: " << buffer << endl;
        
        // Відправляємо відповідь
        string response = "{\"status\":\"ok\"}";
        send(clientSocket, response.c_str(), response.length(), 0);
    }
    closesocket(clientSocket);
}

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData); // Стартуємо мережу

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr = {AF_INET, htons(54000), INADDR_ANY};

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 3);
    cout << "Сервер запущено. Чекаю на клієнтів..." << endl;

    while (true) {
        SOCKET client = accept(serverSocket, NULL, NULL);
        // Створюємо окремий потік для кожного клієнта
        thread(clientHandler, client).detach();
    }
    
    WSACleanup();
    return 0;
}