#include <iostream>
#include <sstream>
#include <cstring>

#include <unistd.h>
#include <sys/socket.h>

#include "ForkServer.hpp"
#include "RequestHandler.hpp"

ForkServer::ForkServer(int port)
    : port(port), forkSocket(new Socket('s')), running(false) {}

ForkServer::~ForkServer() {
  // Ensure resources are released
}

void ForkServer::start() {
  forkSocket->Bind(port);           // Bind the socket to the specified port
  forkSocket->MarkPassive(10);      // Mark the socket as passive with backlog 10
  running = true;

  const char* interface = "enp0s20f0u5";
  if (setsockopt(forkSocket->getSocketId(), SOL_SOCKET, SO_BINDTODEVICE, interface, strlen(interface)) < 0) {
    std::cerr<< "Failed to set the interface" << std::endl;
    forkSocket->Close();
    return;
  }

  std::cout << "[FORK] Listening on port " << port << "...\n";

  // Main loop to accept incoming connections
  while (running) {
    int client = forkSocket->WaitForConnection();

    if (client < 0) {
      if (running)
        std::cerr << "[FORK] Failed to accept client.\n";
      continue;
    }

    // Launch a new thread to handle each client connection
    std::lock_guard<std::mutex> lock(serverMutex);
    clientThreads.emplace_back([this, client]() {
      RequestHandler::handle(client, *this); // Delegate handling to RequestHandler
      close(client); // Close the client socket after handling
    });
  }
}

void ForkServer::stop() {
  if (!running) return;
  running = false;

  std::cout << "[FORK] Stopping ForkServer...\n";
}

void ForkServer::connectToServer(const std::string& ip, int port) {

  // Check if the server is already in the list
  for (RemoteServer* existingServer : servers) {
    if (existingServer->getIP() == ip && existingServer->getPort() == port) {
      std::cout << "[INFO] Servidor en " << ip << ":" << port << " ya está registrado.\n";
      return;  // Skip connecting again
    }
  }

  Socket* socket = new Socket('s', false); // Create a TCP client socket
  const char* interface = "enp0s31f6";
  if (setsockopt(socket->getSocketId(), SOL_SOCKET, SO_BINDTODEVICE, interface, strlen(interface)) < 0) {
    std::cerr<< "Failed to set the interface" << std::endl;
    socket->Close();
    return;
  }

  try {
    socket->MakeConnection(ip.c_str(), port); // Attempt to connect
    std::cout << "[TCP] ➤ Conexión establecida con el servidor en " << ip << ":" << port << "\n";

    RemoteServer* server = new RemoteServer(socket, ip, port);
    requestObjects(*server); // Request list of drawable objects from server
    
    servers.push_back(server); // Keep track of this server
  } catch (const std::exception& e) {
    std::cerr << "[ERROR] No se pudo conectar con el servidor: " << e.what() << std::endl;
    socket->Close();
    delete socket;
  }
}

void ForkServer::disconnectFromServer(const std::string& ip, int port) {
  for (auto it = servers.begin(); it != servers.end(); ++it) {
    RemoteServer* server = *it;
    if (server->getIP() == ip && server->getPort() == port) {
      std::cout << "[TCP] ➤ Desconectando del servidor en " << ip << ":" << port << "\n";

      if (server->getSocket()) {
        server->getSocket()->Close(); // Close the socket gracefully
      }

      delete server;         // Free memory
      servers.erase(it);     // Remove server from list
      return;
    }
  }

  std::cerr << "[TCP] ➤ No se encontró el servidor en IP: " << ip << " y puerto: " << port << "\n";
}

const std::vector<RemoteServer*>& ForkServer::getConnectedServers() const {
  return servers;
}

void ForkServer::requestObjects(RemoteServer& server) {
  const std::string request = "BEGIN/OBJECTS/END";
  server.getSocket()->Write(request.c_str(), request.size()); // Send request
  
  char buffer[2048] = {};
  int bytesRead = server.getSocket()->Read(buffer, sizeof(buffer)); // Read response

  if (bytesRead <= 0) {
    std::cerr << "[TCP] ➤ No se recibió respuesta de objetos desde el servidor: " << server.getIP() << "\n";
    return;
  }

  std::string response(buffer);
  std::vector<std::string> objects;
  std::istringstream stream(response);
  std::string line;

  // Parse each line to extract objects
  while (std::getline(stream, line)) {
    if (line.rfind("BEGIN/OK/", 0) == 0) {
      line = line.substr(9); // Remove "BEGIN/OK/"
    }
    if (line.size() >= 4 && line.compare(line.size() - 4, 4, "/END") == 0) {
      line = line.substr(0, line.size() - 4); // Remove "/END"
    }
    if (!line.empty()) {
      objects.push_back(line); // Store object name
    }
  }

  // Display list of objects received
  std::cout << "[FORK] Objetos del servidor " << server.getIP() << ":\n";
  for (const auto& obj : objects) {
    std::cout << " - " << obj << "\n";
  }

  server.setObjects(objects); // Save objects in the server object
}
