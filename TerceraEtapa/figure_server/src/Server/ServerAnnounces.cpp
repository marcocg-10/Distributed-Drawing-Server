#include "ServerAnnounces.hpp"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

ServerAnnounces::ServerAnnounces(const std::string& ip, int port)
    : serverIP(ip), serverPort(port), running(false) {}

ServerAnnounces::~ServerAnnounces() {
  running = false;
  if (listenerThread.joinable()) {
    listenerThread.join();
  }
}

void ServerAnnounces::start() {
  running = true;
  sendOnlineBroadcast();

  listenerThread = std::thread(&ServerAnnounces::listenForFork, this);
}

void ServerAnnounces::sendDisconnectBroadcast(const std::string& ip, int port) {
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    std::cerr << "Failed to create UDP socket\n";
    return;
  }

  int broadcastEnable = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &broadcastEnable, sizeof(broadcastEnable)) < 0) {
    std::cerr << "Failed to enable broadcast option\n";
    close(sockfd);
    return;
  }

  sockaddr_in destAddr{};
  destAddr.sin_family = AF_INET;
  destAddr.sin_port = htons(port);
  destAddr.sin_addr.s_addr = inet_addr("255.255.255.255");  // Broadcast general

  std::string message = "BEGIN/OFF/SERVIDOR/" + ip + "/" + std::to_string(port) + "/END";

  std::cout << "[UDP] Server offline broadcast sent: " << message << std::endl;

  sendto(sockfd, message.c_str(), message.length(), 0,
         (sockaddr*)&destAddr, sizeof(destAddr));

  close(sockfd);
}


void ServerAnnounces::sendOnlineBroadcast() {
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return;
  }

  int broadcastEnable = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &broadcastEnable, sizeof(broadcastEnable)) < 0) {
    perror("setsockopt");
    close(sockfd);
    return;
  }

  sockaddr_in broadcastAddr{};
  broadcastAddr.sin_family = AF_INET;
  broadcastAddr.sin_port = htons(9000); // Common UDP port
  broadcastAddr.sin_addr.s_addr = inet_addr("255.255.255.255");  // Send to every host

  std::string message = "BEGIN/ON/SERVIDOR/" + serverIP + "/" + std::to_string(serverPort) + "/END";

  if (sendto(sockfd, message.c_str(), message.size(), 0, (sockaddr*)&broadcastAddr, sizeof(broadcastAddr)) < 0) {
    perror("sendto");
  } else {
    std::cout << "[UDP] Servidor online broadcast sent: " << message << std::endl;
  }

  close(sockfd);
}

void ServerAnnounces::listenForFork() {
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return;
  }

  sockaddr_in recvAddr{};
  recvAddr.sin_family = AF_INET;
  recvAddr.sin_port = htons(9000);
  recvAddr.sin_addr.s_addr = INADDR_ANY;

  if (bind(sockfd, (sockaddr*)&recvAddr, sizeof(recvAddr)) < 0) {
    perror("bind");
    close(sockfd);
    return;
  }

  char buffer[1024];
  while (running) {
    sockaddr_in senderAddr{};
    socklen_t addrLen = sizeof(senderAddr);
    int bytes = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (sockaddr*)&senderAddr, &addrLen);
    if (bytes < 0) {
      perror("recvfrom");
      break;
    }

    buffer[bytes] = '\0';
    std::string msg(buffer);

    if (msg == "BEGIN/ON/TENEDOR/END") {
      std::cout << "[UDP] Tenedor detectado. Reenviando info del servidor..." << std::endl;
      sendOnlineBroadcast();
    }
  }

  close(sockfd);
}
