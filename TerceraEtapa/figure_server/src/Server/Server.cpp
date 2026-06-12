#include "Server.hpp"
#include "RequestHandler.hpp"
#include <csignal>
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

Server::Server(int port, FileSystemHandler* handler)
    : port(port), serverSocket(new Socket('s')), fsHandler(handler) {}

Server::~Server() {
}

void Server::start() {
  serverSocket->Bind(port);
  serverSocket->MarkPassive(10);
  std::cout << "HTTP Server listening on port " << port << std::endl;

  while (true) {
    int client = serverSocket->WaitForConnection();

    pid_t pid = fork();
    if (pid < 0) {
      throw std::runtime_error("Fork failed");
      close(client);
    } else if (pid == 0) {
      close(serverSocket->getSocketId());
      RequestHandler::handle(client, fsHandler);
      exit(0);
    } else {
      close(client);
      while (waitpid(-1, nullptr, WNOHANG) > 0);
    }
  }
}
