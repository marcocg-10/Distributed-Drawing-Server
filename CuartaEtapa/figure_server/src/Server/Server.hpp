#ifndef SERVER_HPP
#define SERVER_HPP

#include <atomic>

#include "FileSystemHandler.hpp"
#include "Socket.hpp"

/**
 * @class Server
 * @brief A simple HTTP server that handles client connections using forked child processes.
 * 
 * This server listens on a specified port, accepts incoming connections, and handles
 * each request in a child process using `fork()`. It can be started and stopped cleanly.
 */
class Server {
 private:
  int port;                           ///< Port on which the Server listens.
  Socket* serverSocket;               ///< Main listening socket.
  FileSystemHandler* fsHandler;       ///< Handler used for accessing the file system.
  std::atomic<bool> running = false;  ///< Flag to indicate if the server is running.

 public:
  /**
   * @brief Constructs a Server instance with a specified port and file system handler.
   * 
   * @param port Port number to listen on.
   * @param handler Pointer to a FileSystemHandler used to serve file requests.
   */
  explicit Server(int port, FileSystemHandler* handler);

  /**
   * @brief Destructor. Releases any held resources. Ensures that the server
   * stops and the listening socket is closed.
   */
  ~Server();

  /**
   * @brief Starts the server loop, accepting and handling client requests.
   * For each client connection, the server forks a new process to handle it.
   * This method blocks until the server is stopped.
   */
  void start();

  /**
   * @brief Stops the server execution. Signals the main loop to terminate.
   */
  void stop();
};

#endif  // SERVER_HPP

