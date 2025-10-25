#include "Server_TCP.h"

int main() {
	setlocale(LC_ALL, "Rus");
	ServerTCP server;
	server.connectFormClient();
	return 0;
}