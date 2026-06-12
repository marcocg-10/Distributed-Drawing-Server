#include <ifaddrs.h>
#include <string.h>
#include <arpa/inet.h>

#include <cassert>
#include <csignal>
#include <iostream>
#include <thread>

#include "FileSystemHandler.hpp"
#include "ServerAnnounces.hpp"
#include "Server.hpp"

/// Port number used for server announcement broadcasts.
#define SERVIDOR_PORT 1234
#define FIGURE_PORT 8080

ServerAnnounces* server_announcer = nullptr;
Server* server = nullptr;
pid_t main_pid = getpid();

/**
 * @brief Retrieves the local IP address of the machine. Iterates through 
 * network interfaces and returns the first IPv4 address that starts with
 * "172.16.123.". If none is found, returns "127.0.0.1".
 * 
 * @return Local IP address as a string.
 */
std::string getLocalIP() {
  struct ifaddrs* ifaddr = nullptr;
  struct ifaddrs* ifa = nullptr;
  char ip[INET_ADDRSTRLEN] = {0};

  // Retrieve the list of network interfaces.
  if (getifaddrs(&ifaddr) == -1) {
    return "127.0.0.1";
  }

  for (ifa = ifaddr; ifa != nullptr; ifa = ifa->ifa_next) {
    if (!ifa->ifa_addr || ifa->ifa_addr->sa_family != AF_INET) continue;

    // Skip loopback interface
    if (strcmp(ifa->ifa_name, "lo") == 0) continue;

    void* addr = &((struct sockaddr_in*)ifa->ifa_addr)->sin_addr;
    inet_ntop(AF_INET, addr, ip, INET_ADDRSTRLEN);

    // Return IP if it matches the expected prefix
    if (strncmp(ip, "172.16.123.", 11) == 0) {
      freeifaddrs(ifaddr);
      return std::string(ip);
    }
  }

  // Clean up and fallback to loopback if no valid IP found
  freeifaddrs(ifaddr);
  return "127.0.0.1";
}

/**
 * @brief Signal handler for SIGINT (Ctrl+C). Shuts down the server announcer and
 * server, sends necessary disconnect broadcasts, and deallocates memory.
 * 
 * @param signal Signal number (expected to be SIGINT).
 */
void handle_sigint(int signal) {
  assert(signal);  // Ensure signal is valid

  static bool handled = false;
  if (handled) return;
  handled = true;

  std::cout << "\n[SIGINT] Shutting down...\n";

  std::string local_ip = getLocalIP();

  // Stop and clean up announcer
  if (server_announcer && getpid() == main_pid) {
    server_announcer->sendDisconnectBroadcast(local_ip, FIGURE_PORT);
    server_announcer->stop();
    delete server_announcer;
    server_announcer = nullptr;
  }

  // Stop and clean up server
  if (server) {
    server->stop();
    delete server;
    server = nullptr;
  }

  std::cout << "[INFO] Resources released. Exiting...\n";
  exit(0);
}

/**
 * @brief Entry point for the Server application. Initializes the server, file system handler and
 * announcer, starts their execution, and waits for incoming requests. Sets
 * up signal handling for graceful shutdown.
 * 
 * @return Exit code (0 for success).
 */
int main() {
  // Register SIGINT handler
  signal(SIGINT, handle_sigint);

  // Get local IP and set up server components
  std::string localIP = getLocalIP();

  FileSystemHandler* handler = new FileSystemHandler(); 
  server_announcer = new ServerAnnounces(localIP, FIGURE_PORT);
  server = new Server(FIGURE_PORT, handler);
  
  // Start broadcasting and listening services
  server_announcer->start();
  server->start();
  
  delete handler;
  return 0;
}