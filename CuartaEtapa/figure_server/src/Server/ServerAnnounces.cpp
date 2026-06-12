#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>

#include "ServerAnnounces.hpp"
#include "../Sockets/Socket.hpp"

#define TENEDOR_PORT 4321
#define SERVIDOR_PORT 1234

ServerAnnounces::ServerAnnounces(const std::string& ip, int port)
    : serverIP(ip), serverPort(port), running(false), udpSocket(nullptr) {
  // Initialize the list of target IPs
  targets = {
    // "255.255.255.255",
    "172.16.123.31",
    "172.16.123.47",
    "172.16.123.63",
    "172.16.123.79",
    "172.16.123.95",
    "172.16.123.111"
  };
}

ServerAnnounces::~ServerAnnounces() {
  if (udpSocket) {
    udpSocket->Close();  // Clean up socket
    udpSocket = nullptr;
  }
}

void ServerAnnounces::start() {
  running = true;

  // Create UDP socket for both sending and receiving
  udpSocket = new Socket('d', false);
  udpSocket->Bind(SERVIDOR_PORT);  // Bind to configured port

  // Enable broadcast permission on the socket
  int broadcastEnable = 1;
  if (setsockopt(udpSocket->getSocketId(), SOL_SOCKET, SO_BROADCAST,
      &broadcastEnable, sizeof(broadcastEnable)) < 0) {
    std::cerr << "Failed to enable broadcast option" << std::endl;
  }

  std::cout << "[UDP] Server Announcer running at " << serverIP << " on port " << serverPort << std::endl;

  // Start listener thread for incoming server announcements
  listenerThread = std::thread(&ServerAnnounces::listenForForks, this);
  
  // Broadcast this fork's presence to the network
  sendOnlineBroadcast();
}

void ServerAnnounces::stop() {
  running = false;

  // Send a STOP message to self to unblock recvFrom()
  sockaddr_in selfAddr{};
  selfAddr.sin_family = AF_INET;
  selfAddr.sin_port = htons(SERVIDOR_PORT);  // Same port we're bound to
  selfAddr.sin_addr.s_addr = inet_addr("127.0.0.1");  // Loopback to self

  const std::string stopMessage = "BEGIN/STOP/END";
  udpSocket->sendTo(stopMessage.c_str(), stopMessage.size(), &selfAddr);

  // Wait for listener thread to gracefully terminate
  if (listenerThread.joinable()) {
    listenerThread.join();
  }
}

void ServerAnnounces::listenForForks() {
  Socket* socket = udpSocket;
  char buffer[256];

  while (running) {
    sockaddr_in senderAddr{};
    int bytes = socket->recvFrom(buffer, sizeof(buffer), &senderAddr);

    if (bytes <= 0) continue;  // Ignore failed or empty packets

    buffer[bytes] = '\0';  // Null-terminate the received data
    std::string message(buffer);

      // Detect shutdown trigger sent by stop()
    if (message == "BEGIN/STOP/END") {
      std::cout << "[UDP] Stop signal received. Terminating listener thread.\n";
      break;
    }

    if (message.find("BEGIN/ON/TENEDOR/") == 0 &&
        message.find("/END") != std::string::npos) {
      std::cout << "[UDP] Fork online detected: " << message << std::endl;
      parseMessage(message);
      // If a fork turned on after the server it resends its information
      sendOnlineBroadcast();
    } else if (message.find("BEGIN/OFF/TENEDOR/") == 0 &&
        message.find("/END") != std::string::npos) {
      std::cout << "[UDP] Fork offline detected: " << message << std::endl;
      parseMessage(message);
    }
  }
}

void ServerAnnounces::sendDisconnectBroadcast(const std::string& ip, int port) {
  Socket* socket = udpSocket;

  // Construct the disconnect message
  std::string message = "BEGIN/OFF/SERVIDOR/" + ip + "/" + std::to_string(this->serverPort) + "/END";
  std::cout << "[UDP] Server offline broadcast sent: " << message << std::endl;

  for (const std::string& ip : this->targets) {
    sockaddr_in destAddr{};
    destAddr.sin_family = AF_INET;
    destAddr.sin_port = htons(TENEDOR_PORT);
    destAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    int sent = socket->sendTo(message.c_str(), message.size(), &destAddr);
    if (sent < 0) {
      std::cerr << "[UDP] Failed to send to " << ip << std::endl;
    } else {
      std::cout << "[UDP] Sent to " << ip << ": " << message << std::endl;
    }
  }
}


void ServerAnnounces::sendOnlineBroadcast() {
  Socket* socket = udpSocket;

  // Format message: BEGIN/ON/SERVIDOR/<IP>/<PORT>/END
  std::string message = "BEGIN/ON/SERVIDOR/" + serverIP + "/" + std::to_string(this->serverPort) + "/END";
  std::cout << "[UDP] Server online broadcast sent: " << message << std::endl;

  for (const std::string& ip : this->targets) {
    sockaddr_in destAddr{};
    destAddr.sin_family = AF_INET;
    destAddr.sin_port = htons(TENEDOR_PORT);
    destAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    int sent = socket->sendTo(message.c_str(), message.size(), &destAddr);
    if (sent < 0) {
      std::cerr << "[UDP] Failed to send to " << ip << std::endl;
    } else {
      std::cout << "[UDP] Sent to " << ip << ": " << message << std::endl;
    }
  }
}

void ServerAnnounces::parseMessage(const std::string& message) {
  bool isOn = false;

  // Detect whether server is connecting or disconnecting
  if (message.find("BEGIN/ON/TENEDOR/") == 0) {
    isOn = true;
  } else if (message.find("BEGIN/OFF/TENEDOR/") == 0) {
    isOn = false;
  } else {
    std::cerr << "BEGIN/ERROR/300/Ha sucedido un error en el formato del mensaje: " << message << std::endl;
    return;
  }

  // Extract IP and port from message
  size_t ipStart = message.find("/TENEDOR/") + 9;
  size_t ipEnd = message.find("/", ipStart);
  size_t portEnd = message.find("/END");

  // Basic validation of positions
  if (ipStart == std::string::npos || ipEnd == std::string::npos ||
      portEnd == std::string::npos || ipEnd <= ipStart || portEnd <= ipEnd) {
    std::cerr << "BEGIN/ERROR/300/Ha sucedido un error en el formato del mensaje: " << message << std::endl;
    return;
  }

  std::string ip = message.substr(ipStart, ipEnd - ipStart);
  std::string portStr = message.substr(ipEnd + 1, portEnd - ipEnd - 1);
  int port = std::stoi(portStr);  // Convert string to int

  // Notify the ForkServer to connect or disconnect based on message
  if (isOn) {
    std::cout << "[UDP] ➤ Fork ENCENDIDO detectado en IP: " << ip
              << ", Puerto: " << port << std::endl;
  } else {
    std::cout << "[UDP] ➤ Fork APAGADO detectado en IP: " << ip
              << ", Puerto: " << port << std::endl;
  }
}