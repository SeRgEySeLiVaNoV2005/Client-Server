#include "Client.h"

Client::Client() {
	if (WSAStartup(MAKEWORD(2, 2), &_wsadata_) != 0) {
		WSACleanup();
		return;
	}

	_client_socket_ = socket(AF_INET, SOCK_STREAM, 0);
	if (_client_socket_ == INVALID_SOCKET) {
		cout << "Ошибка при создании сокета клиента..." << endl;
		WSACleanup();
		return;
	}
}

void Client::connectFromServer() {
	_server_addr_.sin_family = AF_INET;
	_server_addr_.sin_port = htons(_port_);
	inet_pton(AF_INET, "127.0.0.1", &_server_addr_.sin_addr);
	if (connect(_client_socket_, (sockaddr*)&_server_addr_, sizeof(_server_addr_)) < 0) {
		cout << "Не получилось подключиться к серверу... Ошибка: " << WSAGetLastError() << endl;
		closesocket(_client_socket_);
		WSACleanup();
		return;
	}

	cout << "Подключение установленно!!!" << endl;
	UI();
}


void Client::UI() {
    char choice;
    string messageToSend;

    while (true) {
        cout << "\nВыберите действие:" << endl;
        cout << "1. Отправить строку на переворот" << endl;
        cout << "0. Отключиться от сервера" << endl;
        cout << "Ваш выбор: ";

        cin >> choice;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == '1') {
            cout << "Введите строку для отправки: ";
            getline(cin, messageToSend);

            string formattedMessage = "1" + messageToSend;

            if (send(_client_socket_, formattedMessage.c_str(), formattedMessage.length(), 0) == SOCKET_ERROR) {
                cerr << "Ошибка отправки сообщения!" << endl;
                break; 
            }

            char buffer[2048]; 
            int bytesReceived = recv(_client_socket_, buffer, sizeof(buffer) - 1, 0);

            if (bytesReceived > 0) {
                buffer[bytesReceived] = '\0'; 

                cout << "Ответ от сервера (перевернутая строка): " << buffer << endl;
            }
            else {
                cerr << "Не удалось получить ответ от сервера или соединение закрыто." << endl;
                break; 
            }
        }
        else if (choice == '0') {
            send(_client_socket_, "0", 1, 0);
            cout << "Отключение от сервера..." << endl;
            break; 
        }
        else {
            cout << "Неверный ввод. Попробуйте еще раз." << endl;
        }
    }
}

Client::~Client() {
	closesocket(_client_socket_);
	WSACleanup();
}