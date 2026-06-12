/**
 *   UCR-ECCI
 *   CI-0123 Proyecto integrador de redes y sistemas operativos
 *
 *   Socket client/server example
 *
 *   Deben determinar la dirección IP del equipo donde van a correr el servidor
 *   para hacer la conexión en ese punto (ip addr)
 *
 **/

#include <stdio.h>
#include <cstring>
#include <unistd.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <string>
#include <iostream>

#include "Sockets/SSLSocket.hpp"

#define PORT 4321
#define BUFSIZE 4096

int main(int argc, char **argv) {
  if (argc != 3) {
    printf("usage: %s <hostname> <portnum>\n", argv[0]);
    return 1;
  }

  const char* hostname = argv[1];
  int port = atoi(argv[2]);
  char buffer[BUFSIZE] = {0};

  SSLSocket *client = new SSLSocket();
  client->InitServer("src/ci0123.pem", "src/ci0123.key");
  client->MakeConnection(hostname, port);

  printf("\n\nConectado con cifrado %s\n", client->GetCipher());
  client->ShowCerts();

  std::string input;

  while (true) {
    std::cout << "\nEscriba su solicitud (o 'SALIR' para cerrar conexión):\n";

    std::getline(std::cin >> std::ws, input);

    if (input == "SALIR") {
      client->Write(input.c_str(), input.length());
      break;
    }

    client->Write(input.c_str(), input.length());

    memset(buffer, 0, BUFSIZE);
    int bytes = client->Read(buffer, BUFSIZE);
    if (bytes <= 0) {
      printf("BEGIN/ERROR/102/Pérdida abrupta de conexión al servidor/END\n");
      break;
    }

    printf("%s\n", buffer);
  }

  return 0;
}
