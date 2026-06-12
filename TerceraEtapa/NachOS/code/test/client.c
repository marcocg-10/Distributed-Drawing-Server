#include "syscall.h"

#define BUFFER_SIZE 256

int main() {
  int client;

  client = Socket(AF_INET_NachOS, SOCK_STREAM_NachOS);
  Connect(client, "192.168.100.34", 8080);

  while (1) {
    int bytesRead;
    char buffer[BUFFER_SIZE];
    
    Write("Escriba su solicitud (o 'SALIR' para cerrar conexión): ", 58, 1);

    bytesRead = Read(buffer, BUFFER_SIZE, 0);

    Write(buffer, bytesRead, client);

    if (buffer[0] == 'S' && buffer[1] == 'A' && buffer[2] == 'L' &&
        buffer[3] == 'I' && buffer[4] == 'R' && (buffer[5] == '\n' || buffer[5] == '\0')) {
      break;
    }
    
    while ((bytesRead = (Read(buffer, BUFFER_SIZE, client))) > 0) {
      Write(buffer, bytesRead, 1);
      if (bytesRead < BUFFER_SIZE) {
        break;
      }
    }
  }
  Close(client);
}
