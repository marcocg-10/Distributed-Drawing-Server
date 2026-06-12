#ifndef SERVER_ANNOUNCES_HPP
#define SERVER_ANNOUNCES_HPP

#include <string>
#include <thread>
#include <atomic>

class ServerAnnounces {
 public:
  /**
  * @brief Construct a new Server Announces object
  * 
  * @param ip Server IP.
  * @param port Port the server listens on.
  */
  ServerAnnounces(const std::string& ip, int port);

  /**
   * @brief Destroy the Server Announces object.
   * 
   */
  ~ServerAnnounces();

  /**
   * @brief Method to send broadcast informing that the server is online, listens
   * for fork connections.
   * 
   */
  void start();

  /**
   * @brief Method to send broadcast informing that the server is disconnecting.
   * 
   * @param ip Server IP.
   * @param port Port the server listens on.
   */
  void sendDisconnectBroadcast(const std::string& ip, int port);

 private:
  std::string serverIP;       ///< IP corresponding to server.
  int serverPort;             ///< Port the server listens on.
  std::thread listenerThread; ///< Thread dedicated to listening for fork connections.
  bool running;               ///< Indicates if listener thread is still listening for fork conections.

  /**
   * @brief Method that broadcast a message indicating the server is online.
   * 
   */
  void sendOnlineBroadcast();

  /**
   * @brief Method for listener thread to keep on listening for fork connections.
   * 
   */
  void listenForFork();
};

#endif // SERVER_ANNOUNCES_HPP
