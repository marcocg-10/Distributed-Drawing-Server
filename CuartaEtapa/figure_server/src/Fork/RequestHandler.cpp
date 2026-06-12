#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <sstream>
#include <string>
#include <iostream>
#include <cstring>

#include "RequestHandler.hpp"
#include "Socket.hpp"
#include "ForkServer.hpp"

#define BUFSIZE 4096  // Buffer size for reading client requests

void RequestHandler::handle(int client, ForkServer& forkServer) {
  char buffer[BUFSIZE] = {0};  // Initialize buffer with zeros
  int bytes;                   // Stores number of bytes read

  // Create socket wrapper for the client connection
  Socket* clientSocket = new Socket(client);

  // Main request handling loop
  while (true) {
    memset(buffer, 0, BUFSIZE);  // Clear buffer before each read
    bytes = clientSocket->Read(buffer, BUFSIZE - 1);  // Read client request

    // Handle read errors or connection closure
    if (bytes <= 0) {
      if (bytes == 0) {
        break;  // Client closed connection
      }
      std::cerr << "[ERROR] Invalid request received from client.\n";
      continue;
    }

    // Null-terminate the received data and convert to string
    buffer[bytes] = '\0';
    std::string request(buffer);

    std::cout << "[REQUEST] " << request << std::endl;  // Log the request

    // Handle exit command
    if (strcmp(buffer, "exit\n") == 0) {
      break;
    }

        // Only process requests that begin with "GET"
    if (request.rfind("GET", 0) != 0) {
      std::string error = "BEGIN/ERROR/200/Solicitud inválida de cliente/END\n";
      clientSocket->Write(error.c_str(), error.length());
      continue;
    }

    handleRequest(clientSocket, request, forkServer);
  }

  clientSocket->Close();  // Close client connection
}

void RequestHandler::handleRequest(Socket* client, std::string request, ForkServer& forkServer) {
  // Trim trailing spaces/newlines
  while (!request.empty() && isspace(request.back())) {
    request.pop_back();
  }

  std::stringstream buffer;
  std::string response;

  if (request == "GET LISTA") {
    const auto& servers = forkServer.getConnectedServers();

    if (servers.empty()) {
      buffer << "La lista de servidores está vacía.\n";
    } else {
      for (const auto& server : servers) {
        buffer << "Servidor en " << server->getIP() << ":" << server->getPort() << "\n";
        const auto& objs = server->getObjects();
        if (objs.empty()) {
          buffer << "  (Sin objetos)\n";
        } else {
          for (const auto& obj : objs) {
            buffer << "  - " << obj << "\n";
          }
        }
      }
    }

    response = buffer.str();
    client->Write(response.c_str(), response.length());
    return;
  }

  // Handle requests of the form GET IP:PORT/filename
  if (request.rfind("GET ", 0) == 0) {
    std::string path = request.substr(4);  // Remove "GET "

    // Expected format: IP:PORT/filename
    size_t colonPos = path.find(':');
    size_t slashPos = path.find('/');

    if (colonPos == std::string::npos || slashPos == std::string::npos || colonPos > slashPos) {
      std::string error = "BEGIN/ERROR/200/Solicitud inválida de cliente/END\n";
      client->Write(error.c_str(), error.length());
      return;
    }

    std::string ip = path.substr(0, colonPos);
    int port = std::stoi(path.substr(colonPos + 1, slashPos - colonPos - 1));
    std::string filename = path.substr(slashPos + 1);

    const auto& servers = forkServer.getConnectedServers();
    RemoteServer* target = nullptr;

    // Find matching server
    for (auto* server : servers) {
      if (server->getIP() == ip && server->getPort() == port) {
        target = server;
        break;
      }
    }

    if (!target) {
      std::string error = "BEGIN/ERROR/100/Servidor no alcanzable/END\n";
      client->Write(error.c_str(), error.length());
      return;
    }

    // Check if server has the requested object
    const auto& objs = target->getObjects();
    auto it = std::find(objs.begin(), objs.end(), filename);

    if (it == objs.end()) {
      std::string error = "BEGIN/ERROR/201/Dibujo no encontrado/END\n";
      client->Write(error.c_str(), error.length());
      return;
    }
    
    Socket* temp_socket = new Socket('s', false);

    const char* interface = "enp0s31f6";
    if (setsockopt(temp_socket->getSocketId(), SOL_SOCKET, SO_BINDTODEVICE, interface, strlen(interface)) < 0) {
      std::cerr<< "Failed to set the interface" << std::endl;
      temp_socket->Close();
      return;
    }

    temp_socket->MakeConnection(target->getIP().c_str(), target->getPort());

    // Make the request to the target server
    std::string getRequest = "BEGIN/GET/" + filename + "/END";
    temp_socket->Write(getRequest.c_str(), getRequest.length());

    char serverResponse[BUFSIZE * 2] = {0};
    temp_socket->Read(serverResponse, sizeof(serverResponse));

    client->Write(serverResponse, strlen(serverResponse));
    return;
  }

  // Unknown GET command
  std::string error = "BEGIN/ERROR/403/Comando GET no reconocido/END\n";
  client->Write(error.c_str(), error.length());
}
