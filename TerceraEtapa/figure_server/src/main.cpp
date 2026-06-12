#include "ServerAnnounces.hpp"
#include "FileSystemHandler.hpp"
#include "Server.hpp"
#include <signal.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <arpa/inet.h>

ServerAnnounces* announce = nullptr;
int PORT = 0;
int server_fd = -1;

std::string getLocalIP() {
  struct ifaddrs *ifaddr, *ifa;
  char ip[INET_ADDRSTRLEN] = {0};

  if (getifaddrs(&ifaddr) == -1) {
    return "127.0.0.1";
  }

  for (ifa = ifaddr; ifa != nullptr; ifa = ifa->ifa_next) {
    if (ifa->ifa_addr == nullptr) continue;

    if (ifa->ifa_addr->sa_family == AF_INET &&
        strcmp(ifa->ifa_name, "lo") != 0) {
      void* addr = &((struct sockaddr_in *)ifa->ifa_addr)->sin_addr;
      inet_ntop(AF_INET, addr, ip, INET_ADDRSTRLEN);
      break;
    }
  }

  freeifaddrs(ifaddr);
  return std::string(ip);
}

void handle_sigint(int sig) {
  static bool handled = false;
  if (handled) return;  // Ignore repeated calls

  handled = true;

  std::cout << "\nCaught signal " << sig << ", shutting down server..." << std::endl;

  std::string localIP = getLocalIP();

  announce->sendDisconnectBroadcast(localIP, PORT);

  if (server_fd != -1) {
    close(server_fd);
  }

  exit(0);
}

int main() {
  signal(SIGINT, handle_sigint);

  std::string localIP = getLocalIP();
  int myPort = 8080;

  // Inicia anuncio UDP
  announce = new ServerAnnounces(localIP, myPort);
  announce->start();

  // Inicia servidor TCP
  FileSystemHandler* handler = new FileSystemHandler();
  Server server(myPort, handler);
  server.start();

  delete announce;
  delete handler;
  return 0;
}