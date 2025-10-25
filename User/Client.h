#pragma once
#define NOMINMAX
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <iostream>
#include <string>
#include <limits>
#include <locale.h>
#pragma comment(lib, "ws2_32.lib")

using namespace std;

class Client {
private:
	WSAData _wsadata_;
	SOCKET _client_socket_, _server_socket_;
	sockaddr_in _client_addr_{}, _server_addr_{};
	int _port_ = 12345;
	char _buffer_[1024];
	void UI();
	void SendingAMessageToTheServer();
public:
	Client();
	void connectFromServer();
	~Client();
};