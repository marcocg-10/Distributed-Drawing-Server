#include <unistd.h>
#include <sys/wait.h>

#include <csignal>
#include <iostream>

#include "RequestHandler.hpp"
#include "Server.hpp"
#include "Socket.hpp"

Server::Server(int port, FileSystemHandler* handler)
    : port(port), serverSocket(new Socket('s')), fsHandler(handler) {}

Server::~Server() {
  // Ensure resources are released
}

void Server::start() {
  serverSocket->Bind(port);
  serverSocket->MarkPassive(10);
  running = true;

  std::cout << "[SERVER] Listening on port " << port << "...\n";

  while (running) {
    int client = serverSocket->WaitForConnection();

    // If socket was closed from another thread or stop() was called
    if (!running || client < 0) {
      break;
    }

    pid_t pid = fork();
    if (pid < 0) {
      // Child process
      std::cerr << "Server::start(): Fork failed" << std::endl;
      close(client);
      continue;
    } else if (pid == 0) {
      close(serverSocket->getSocketId());
      RequestHandler::handle(client, fsHandler);
      exit(0);
    } else {
      // Parent process
      close(client);
      // Reap zombie children
      while (waitpid(-1, nullptr, WNOHANG) > 0);
    }
  }
}

void Server::stop() {
  if (!running) return;
  running = false;

  std::cout << "[SERVER] Stopping server...\n";
}
