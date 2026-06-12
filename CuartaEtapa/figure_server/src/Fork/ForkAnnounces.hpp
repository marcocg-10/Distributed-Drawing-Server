#ifndef FORK_ANNOUNCES_HPP
#define FORK_ANNOUNCES_HPP

#include <string>
#include <thread>
#include <vector>

#include "ForkServer.hpp"
#include "../Sockets/Socket.hpp"

/**
 * @class ForkAnnounces
 * @brief Handles UDP-based server discovery and presence announcements for the Fork.
 *
 * This class listens for server broadcast messages indicating availability,
 * and also broadcasts its own presence and shutdown. It runs a background
 * listener thread and interacts with ForkServer to manage server connections.
 */
class ForkAnnounces {
 public:
  /**
   * @brief Constructs a ForkAnnounces object.
   * 
   * @param ip The IP address this Fork will advertise.
   * @param port The port this Fork listens on for UDP messages.
   * @param forkServer A pointer to the associated ForkServer instance.
   */
  ForkAnnounces(const std::string& ip, int port, ForkServer* forkServer);

  /**
   * @brief Destructor. Closes the listener Socket.
   */
  ~ForkAnnounces();

  /**
   * @brief Starts the announcement system and listener thread.
   * Sends an initial broadcast and begins monitoring for server messages.
   */
  void start();

  /**
   * @brief Stops the listener thread gracefully.
   * Sends a special message to unblock recvFrom() and joins the thread.
   */
  void stop();

  /**
   * @brief Broadcasts a disconnect message to signal this Fork is going offline.
   * 
   * @param ip The IP address to include in the disconnect message.
   * @param port The port to include in the disconnect message.
   */
  void sendDisconnectBroadcast(const std::string& ip, int port);

 private:
  std::string forkIP;           ///< IP address this Fork advertises
  int forkPort;                 ///< UDP listening port for server announcements
  std::thread listenerThread;   ///< Thread that listens for incoming server messages
  ForkServer* forkServer;       ///< Pointer to the ForkServer that manages TCP server connections
  bool running;                 ///< Flag to control the listening loop
  Socket* udpSocket = nullptr;  ///< Shared UDP socket used for send and receive
  std::vector<std::string> targets;

  /**
   * @brief Background thread function to receive and process server messages.
   * Listens for "ON", "OFF", and special "STOP" messages.
   */
  void listenForServers();

  /**
   * @brief Sends a broadcast message indicating this Fork is online.
   */
  void sendOnlineBroadcast();

  /**
   * @brief Parses a received UDP message and triggers connect/disconnect.
   * 
   * @param message The raw UDP message string.
   */
  void parseMessage(const std::string& message);
};

#endif  // FORK_ANNOUNCES_HPP
