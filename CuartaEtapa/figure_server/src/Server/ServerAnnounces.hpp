#ifndef SERVER_ANNOUNCES_HPP
#define SERVER_ANNOUNCES_HPP

#include <string>
#include <thread>
#include <vector>

#include "../Sockets/Socket.hpp"

/**
 * @class ServerAnnounces
 * @brief Handles UDP-based server discovery and presence announcements for the Server.
 *
 * This class listens for fork server broadcast messages indicating availability,
 * and also broadcasts its own presence and shutdown. It runs a background
 * listener thread.
 */
class ServerAnnounces {
 public:
   /**
   * @brief Constructs a ServerAnnounces object.
   * 
   * @param ip The IP address this Fork will advertise.
   * @param port The port this Fork listens on for UDP messages.
   */
  ServerAnnounces(const std::string& ip, int port);

  /**
   * @brief Destructor. Closes the listener Socket.
   */
  ~ServerAnnounces();

  /**
   * @brief Starts the announcement system and listener thread.
   * Sends an initial broadcast and begins monitoring for fork messages.
   */
  void start();

  /**
   * @brief Stops the listener thread gracefully.
   * Sends a special message to unblock recvFrom() and joins the thread.
   */
  void stop();

  /**
   * @brief Broadcasts a disconnect message to signal this Server is going offline.
   * 
   * @param ip The IP address to include in the disconnect message.
   * @param port The port to include in the disconnect message.
   */
  void sendDisconnectBroadcast(const std::string& ip, int port);

 private:
  std::string serverIP;         ///< IP address this Server advertises
  int serverPort;               ///< UDP listening port for fork announcements
  std::thread listenerThread;   ///< Thread that listens for incoming fork messages
  bool running;                 ///< Flag to control the listening loop
  Socket* udpSocket = nullptr;  ///< Shared UDP socket used for send and receive
  std::vector<std::string> targets;

  /**
   * @brief Background thread function to receive and process fork messages.
   * Listens for "ON", "OFF", and special "STOP" messages.
   */
  void listenForForks();

  /**
   * @brief Sends a broadcast message indicating this Server is online.
   */
  void sendOnlineBroadcast();

  /**
   * @brief Parses a received UDP message.
   * 
   * @param message The raw UDP message string.
   */
  void parseMessage(const std::string& message);
};

#endif // SERVER_ANNOUNCES_HPP
