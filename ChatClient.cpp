#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <string>

#pragma comment(lib, "ws2_32.lib")

void receiveMessages(SOCKET clientSocket) {
    char buffer[1024];
    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            std::cout << "\n" << buffer << std::endl;
        }
        else {
            std::cout << "\nСоединение с сервером потеряно." << std::endl;
            break;
        }
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::locale::global(std::locale(".UTF8"));
    std::cout.imbue(std::locale());
    std::cin.imbue(std::locale());

    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cout << "Ошибка инициализации Winsock: " << result << std::endl;
        return 1;
    }

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        std::cout << "Ошибка создания сокета: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    std::cout << "Подключение к серверу..." << std::endl;

    int connectResult = connect(clientSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr));

    if (connectResult == SOCKET_ERROR) {
        std::cout << "Не удалось подключиться к серверу: " << WSAGetLastError() << std::endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }


    std::string myName;
    std::cout << "Введите ваш никнейм: ";
    std::getline(std::cin, myName);

    if (myName.empty()) {
        myName = "Аноним";
    }

    send(clientSocket, myName.c_str(), myName.length(), 0);

    std::cout << "Вы успешно подключились к чату!" << std::endl;


    std::thread receiveThread(receiveMessages, clientSocket);

    std::string message;
    while (true) {
        std::cout << "[Вы]: ";
        std::getline(std::cin, message);

        if (message == "exit") {
            break;
        }

        if (!message.empty()) {
            send(clientSocket, message.c_str(), message.length(), 0);
        }
    }

    receiveThread.detach();

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}
