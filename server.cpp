#include <iostream>
#include <clocale>
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <string>

#pragma comment(lib, "ws2_32.lib")


void handleClient(SOCKET clientSocket, SOCKET otherClientSocket, int clientNumber) {
	char buffer[1024];
	std::string clientName = "Клиент " + std::to_string(clientNumber);

	memset(buffer, 0, sizeof(buffer));

	int nameBytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
	if (nameBytes > 0) {
		buffer[nameBytes] = '\0';
		clientName = buffer;
		std::cout << "[Сервер]: Клиент " << clientNumber << " установил никнейм: " << clientName << std::endl;
	}

	while (true) {
		memset(buffer, 0, sizeof(buffer));

		int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

		if (bytesReceived > 0) {
			buffer[bytesReceived] = '\0';

			std::string fullMessage = "[" + clientName + "]: " + buffer;

			send(otherClientSocket, fullMessage.c_str(), fullMessage.length(), 0);
		}
		else if (bytesReceived == 0) {
			std::cout << clientName << " отключился." << std::endl;
			break;
		}
		else {
			std::cout << "Ошибка чтения у " << clientName << ": " << WSAGetLastError() << std::endl;
			break;
		}
	}

	closesocket(clientSocket);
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

	SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (listenSocket == INVALID_SOCKET) {
		std::cout << "Ошибка создания сокета: " << WSAGetLastError() << std::endl;
		WSACleanup();
		return 1;
	}

	sockaddr_in serverAddr;
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(8080);
	serverAddr.sin_addr.s_addr = INADDR_ANY;

	int bindResult = bind(listenSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr));

	if (bindResult == SOCKET_ERROR) {
		std::cout << "Ошибка привязки сокета (bind): " << WSAGetLastError() << std::endl;
		closesocket(listenSocket);
		WSACleanup();
		return 1;
	}

	int listenResult = listen(listenSocket, SOMAXCONN);

	if (listenResult == SOCKET_ERROR) {
		std::cout << "Ошибка включения прослушивания (listen): " << WSAGetLastError() << std::endl;
		closesocket(listenSocket);
		WSACleanup();
		return 1;
	}

	sockaddr_in clientAddr;
	int clientAddrSize = sizeof(clientAddr);

	SOCKET clientSocket1 = accept(listenSocket, (SOCKADDR*)&clientAddr, &clientAddrSize);

	if (clientSocket1 == INVALID_SOCKET) {
		std::cout << "Ошибка при принятии подключения: " << WSAGetLastError() << std::endl;
		closesocket(listenSocket);
		WSACleanup();
		return 1;
	}

	SOCKET clientSocket2 = accept(listenSocket, (SOCKADDR*)&clientAddr, &clientAddrSize);

	if (clientSocket2 == INVALID_SOCKET) {
		std::cout << "Ошибка при принятии подключения: " << WSAGetLastError() << std::endl;
		closesocket(listenSocket);
		WSACleanup();
		return 1;
	}

	std::thread thread1(handleClient, clientSocket1, clientSocket2 , 1);
	std::thread thread2(handleClient, clientSocket2, clientSocket1, 2);

	thread1.join();
	thread2.join();

	closesocket(listenSocket);
	WSACleanup();
}