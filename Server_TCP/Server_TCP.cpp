#include "Server_TCP.h"
#include <string> 

ServerTCP::ServerTCP() {
	if (WSAStartup(MAKEWORD(2, 2), &_wsadata_) != 0) {
		cout << "WSAStartup ERROR..." << endl;
		WSACleanup();
		return;
	}

	_server_socket_ = socket(AF_INET, SOCK_STREAM, 0);
	if (_server_socket_ == INVALID_SOCKET) {
		cout << "Не удалось создать сокет сервера..." << endl;
		WSACleanup();
		return;
	}
}

void ServerTCP::connectFormClient() {
	_server_addr_.sin_family = AF_INET;
	_server_addr_.sin_port = htons(_port_);
	_server_addr_.sin_addr.s_addr = INADDR_ANY;

	if (bind(_server_socket_, (sockaddr*)&_server_addr_, sizeof(_server_addr_)) == SOCKET_ERROR) {
		cout << "Не удалось соединить сокет с локальным адрессом..." << endl;
		closesocket(_server_socket_);
		WSACleanup();
		return;
	}

	listen(_server_socket_, MAX_COUNT_CLIENTS);
	cout << "Сервер запущен и слушает порт " << _port_ << endl;

	while (true) {
		if (vecThread.size() >= MAX_COUNT_CLIENTS) {
			cout << "Сервер достиг максимального числа подключений. Новые клиенты не принимаются." << endl;
			
			
			this_thread::sleep_for(1s);
			continue;
		}

		
		
		SOCKET clientSocket;
		sockaddr_in clientAddr;
		int clientAddrSize = sizeof(clientAddr);

		clientSocket = accept(_server_socket_, (sockaddr*)&clientAddr, &clientAddrSize);

		if (clientSocket == INVALID_SOCKET) {
			cerr << "Ошибка accept: " << WSAGetLastError() << endl;
			continue;
		}
		vecThread.push_back(thread(&ServerTCP::handleClient, this, vecThread.size() + 1, clientSocket));
		vecThread.back().detach(); 
	}
}


void ServerTCP::handleClient(int indexClient, SOCKET clientSocket) {
	cout << "Клиент с номером " << indexClient << " подключён..." << endl;
	char buffer[1024];

	while (true) {
		int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

		if (bytesReceived > 0) {
			buffer[bytesReceived] = '\0';

			string message = buffer;

			cout << "Получено от клиента " << indexClient << ": " << message << endl;

			if (!message.empty()) {
				switch (message[0]) {
				case '1': {
					string payload = message.substr(1);
					cout << "Получен текст от клиента " << indexClient << ": " << payload << endl;

					reverse(payload.begin(), payload.end());
					cout << "Отправляем обратно клиенту " << indexClient << ": " << payload << endl;

					int bytesSent = send(clientSocket, payload.c_str(), payload.length(), 0);

					if (bytesSent == SOCKET_ERROR) {
						cerr << "Ошибка send для клиента " << indexClient << ". Код: " << WSAGetLastError() << endl;
					}
					break;
				}
				case '0':
					cout << "Клиент " << indexClient << " запросил выход..." << endl;
					closesocket(clientSocket);
					return;
				}
			}
		}
		else if (bytesReceived == 0) {
			cout << "Клиент " << indexClient << " отключился." << endl;
			break; 
		}
		else {
			cerr << "Ошибка recv для клиента " << indexClient << ". Код ошибки: " << WSAGetLastError() << endl;
			break; 
		}
	}

	closesocket(clientSocket);
	cout << "Соединение с клиентом " << indexClient << " закрыто." << endl;
}

ServerTCP::~ServerTCP() {
	closesocket(_server_socket_);
	WSACleanup();
}