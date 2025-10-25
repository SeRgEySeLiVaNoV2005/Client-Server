#pragma once
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <thread>
#include <vector>
#include <chrono>
#include <algorithm>
#include <iostream>
#include <locale.h>
#pragma comment(lib, "ws2_32.lib")

#define MAX_COUNT_CLIENTS 30
using namespace std;

class ServerTCP {
private:
	WSAData _wsadata_;
	SOCKET _server_socket_; 
	sockaddr_in _server_addr_{}, _client_addr_{};
	int _port_ = 12345;

	vector<thread> vecThread;

	void handleClient(int indexClient, SOCKET clientSocket);

public:
	ServerTCP();
	void connectFormClient();
	~ServerTCP();
};