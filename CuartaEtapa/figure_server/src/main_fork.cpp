#include <ifaddrs.h>
#include <string.h>
#include <arpa/inet.h>

#include <cassert> 
#include <csignal>
#include <iostream>
#include <thread>

#include "ForkAnnounces.hpp"
#include "ForkServer.hpp"

/// Port number used for fork announcement broadcasts.
#define TENEDOR_PORT 4321

ForkAnnounces* fork_announcer = nullptr;
ForkServer* fork_server = nullptr;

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
 * @brief Signal handler for SIGINT (Ctrl+C). Shuts down the fork announcer and
 * fork server, sends necessary disconnect broadcasts, and deallocates memory.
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
  if (fork_announcer) {
    fork_announcer->sendDisconnectBroadcast(local_ip, TENEDOR_PORT);
    // fork_announcer->stop();
    // delete fork_announcer;
    fork_announcer = nullptr;
  }

  // Stop and clean up server
  if (fork_server) {
    fork_server->stop();
    // delete fork_server;
    fork_server = nullptr;
  }

  std::cout << "[INFO] Resources released. Exiting...\n";
  exit(0);
}

/**
 * @brief Entry point for the Fork application. Initializes the fork server and
 * announcer, starts their execution, and waits for incoming HTTP requests. Sets
 * up signal handling for graceful shutdown.
 * 
 * @return Exit code (0 for success).
 */
int main() {
  // Register SIGINT handler
  signal(SIGINT, handle_sigint);

  // Get local IP and set up server components
  std::string local_ip = getLocalIP();
  const int my_port = 4040;

  fork_server = new ForkServer(my_port);
  fork_announcer = new ForkAnnounces(local_ip, TENEDOR_PORT, fork_server);

  // Start broadcasting and listening services
  fork_announcer->start();
  fork_server->start();

  return 0;
}
