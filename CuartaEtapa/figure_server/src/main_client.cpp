#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <string>
#include <iostream>

#include "Socket.hpp"

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("usage: %s <hostname> <portnum>\n", argv[0]);
    return 1;
  }

  const char* hostname = argv[1];
  int port = atoi(argv[2]);

  try {
    Socket* client = new Socket('s', false);
    client->MakeConnection(hostname, port);

    std::cout << "\n\nConexión establecida con el servidor (sin cifrado SSL).\n";

    const int BUFFER_SIZE = 1024;
    char buf[BUFFER_SIZE];
    int bytes;
    std::string input;

    while (true) {
      std::cout << "\nEscriba el nombre del archivo (ej. GET 172.16.123.101:8080/cat.txt), ";
      std::cout << "\"GET LISTA\" para ver archivos disponibles en todos los servidores o \"exit\" para terminar:\n> ";
      std::getline(std::cin >> std::ws, input);

      if (input == "exit") {
        std::cout << "Cerrando conexión.\n";
        break;
      }

      client->Write(input.c_str(), input.length());

      std::cout << "\nRespuesta del servidor:\n";

      while (true) {
        memset(buf, 0, BUFFER_SIZE);
        bytes = client->Read(buf, BUFFER_SIZE - 1);

        if (bytes < 0) {
          std::cout << "[ERROR] Error de lectura desde el servidor.\n";
          break;
        }

        if (bytes == 0) {
          std::cout << "[INFO] El servidor cerró la conexión.\n";
          break;
        }

        buf[bytes] = '\0';
        std::cout << buf;

        if (bytes < BUFFER_SIZE - 1) {
          break;
        }
      }

      std::cout << std::endl;
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 2;
  }

  return 0;
}
