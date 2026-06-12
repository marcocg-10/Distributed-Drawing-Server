#ifndef REQUEST_HANDLER_HPP
#define REQUEST_HANDLER_HPP

#include "Socket.hpp"
#include "ForkServer.hpp"

/**
 * @class RequestHandler
 * @brief Handles client requests for a ForkServer using a custom protocol or HTTP.
 *
 * This class provides static methods to manage incoming client requests over a TCP socket.
 */
class RequestHandler {
 public:
  /**
   * @brief Handles a client socket connection by dispatching the request to either
   *        the custom protocol or HTTP handler.
   *
   * @param client The raw socket file descriptor for the client connection.
   * @param forkServer A reference to the ForkServer managing remote servers.
   */
  static void handle(int client, ForkServer& forkServer);

  /**
   * @brief Processes a custom protocol request such as LISTA or GET/<object>.
   * This function parses and handles commands in plain text format, interacting
   * with connected remote servers to return data such as available objects or specific drawings.
   *
   * @param clientSocket A pointer to the Socket object representing the client.
   * @param request The raw string containing the protocol request.
   * @param forkServer A reference to the ForkServer managing remote servers.
   */
  static void handleRequest(Socket* clientSocket, std::string request, ForkServer& forkServer);
};

#endif  // REQUEST_HANDLER_HPP
