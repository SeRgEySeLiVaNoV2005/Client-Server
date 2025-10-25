#include "Client.h"
#include <locale.h>

int main() {
	setlocale(LC_ALL, "Rus");
	Client client;
	client.connectFromServer();
	return 0;
}