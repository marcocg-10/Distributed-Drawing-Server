#ifndef SERVER_HPP
#define SERVER_HPP

#include "Socket.hpp"
#include "FileSystemHandler.hpp"

class Server {
 private:
  int port;                     ///< Port to listen on in the server.
  Socket* serverSocket;         ///< Socket object for the server.
  FileSystemHandler* fsHandler; ///< File system handler.

 public:
  /**
   * @brief Construct a new Server object
   * 
   * @param port Port to listen on.
   * @param handler File system handler.
   */
  explicit Server(int port, FileSystemHandler* handler);
  
  /**
   * @brief Destroy the Server object.
   * 
   */
  ~Server();

  /**
   * @brief Method that starts the server, waits for connection
   * handles them with fork.
   * 
   */
  void start();
};

#endif
