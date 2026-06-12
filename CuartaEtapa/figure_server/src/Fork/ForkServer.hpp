#ifndef FORK_SERVER_HPP
#define FORK_SERVER_HPP

#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>

#include "Socket.hpp"
#include "RemoteServer.hpp"

/**
 * @class ForkServer
 * @brief Handles incoming HTTP connections and manages remote server communication.
 *
 * The ForkServer listens for HTTP client requests on a specified port, handles each
 * request in a dedicated thread, and can connect to or disconnect from remote servers
 * to retrieve and manage drawable objects.
 */
class ForkServer {
 public:
  /**
   * @brief Constructs a ForkServer instance. Initializes the listening socket
   * on the given port but does not start it.
   * 
   * @param port Port number where the ForkServer will listen for incoming connections.
   */
  explicit ForkServer(int port);

  /**
   * @brief Destructor for ForkServer. Cleans up connected remote servers and
   * ensures sockets are closed.
   */
  ~ForkServer();

  /**
   * @brief Starts the server loop.
   * 
   * Binds the socket, listens for incoming client connections, and
   * spawns a thread to handle each client independently.
   */
  void start();

  /**
   * @brief Stops the server execution. Signals the main loop to terminate and
   * waits for all active client-handling threads to complete.
   */
  void stop();

  /**
   * @brief Establishes a connection to a new remote server. Upon success,
   * requests the list of drawable objects from the server and stores them for further use.
   * 
   * @param ip IP address of the remote server.
   * @param port Port number of the remote server.
   */
  void connectToServer(const std::string& ip, int port);

  /**
   * @brief Disconnects from a previously connected remote server. Closes the
   * socket connection and removes the server from the internal list.
   * 
   * @param ip IP address of the remote server.
   * @param port Port number of the remote server.
   */
  void disconnectFromServer(const std::string& ip, int port);

  /**
   * @brief Gets the list of currently connected remote servers.
   * 
   * @return A constant reference to a vector of RemoteServer pointers.
   */
  const std::vector<RemoteServer*>& getConnectedServers() const;

 private:
  int port;                                ///< Port on which the ForkServer listens.
  Socket* forkSocket;                      ///< Main listening socket.
  std::atomic<bool> running;               ///< Flag to indicate if the server is running.
  std::vector<RemoteServer*> servers;      ///< List of connected remote servers.
  std::vector<std::thread> clientThreads;  ///< Threads handling client connections.
  std::mutex serverMutex;                  ///< Mutex to protect access to shared data.
  bool forkSocketClosed = false;           ///< Whether the socket has already been closed.

  /**
   * @brief Sends a request to a remote server to retrieve available drawable objects.
   * Parses the server's response and stores the object names internally.
   * 
   * @param server Reference to a connected RemoteServer instance.
   */
  void requestObjects(RemoteServer& server);
};

#endif  // FORK_SERVER_HPP

