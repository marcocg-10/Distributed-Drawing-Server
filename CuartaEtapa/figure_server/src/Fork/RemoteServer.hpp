#ifndef REMOTE_SERVER_HPP
#define REMOTE_SERVER_HPP

#include <string>
#include <vector>

#include "Socket.hpp"

/**
 * @class RemoteServer
 * @brief Represents a remote server connected via TCP in the Fork system.
 *
 * This class stores the associated socket, IP address, port, and a list of
 * drawable objects available from the server.
 */
class RemoteServer {
 public:
  /**
   * @brief Constructs a RemoteServer object.
   * 
   * @param socket Pointer to the TCP socket connected to the server.
   * @param ip IP address of the server.
   * @param port Port number of the server.
   */
  RemoteServer(Socket* socket, const std::string& ip, int port);

  /**
   * @brief Gets the associated socket.
   * 
   * @return Pointer to the socket used for communication.
   */
  Socket* getSocket() const;

  /**
   * @brief Gets the IP address of the server.
   * 
   * @return Server IP as a string.
   */
  std::string getIP() const;

  /**
   * @brief Gets the port of the server.
   * 
   * @return Server port as an integer.
   */
  int getPort() const;

  /**
   * @brief Sets the list of drawable objects offered by the server.
   * 
   * @param objs Vector of object names.
   */
  void setObjects(const std::vector<std::string>& objs);

  /**
   * @brief Retrieves the list of drawable objects.
   * 
   * @return Constant reference to the vector of object names.
   */
  const std::vector<std::string>& getObjects() const;

 private:
  Socket* socket;                    ///< TCP socket to the server
  std::string ip;                    ///< IP address of the server
  int port;                          ///< Port number of the server
  std::vector<std::string> objects;  ///< List of drawable objects
};

#endif  // REMOTE_SERVER_HPP
