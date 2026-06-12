#ifndef REQUEST_HANDLER_HPP
#define REQUEST_HANDLER_HPP

#include "FileSystemHandler.hpp"
#include "Socket.hpp"

/**
 * @class RequestHandler
 * @brief Handles incoming client requests and routes them appropriately.
 *
 * The handler uses a provided FileSystemHandler to access and serve files or drawings,
 * and communicates with the client using a Socket.
 */
class RequestHandler {
 public:
  /**
   * @brief Handles a new incoming connection from a client.
   * This method reads from the socket, determines the type of request
   * (custom protocol or HTTP), and delegates the processing accordingly.
   * 
   * @param client The file descriptor of the connected client socket.
   * @param handler Pointer to a FileSystemHandler instance for file access.
   */
  static void handle(int client, FileSystemHandler* handler);

  /**
   * @brief Processes custom protocol requests (e.g., BEGIN/OBJECTS/END).
   * This function parses and validates the custom formatted requests
   * and executes actions like listing available files or retrieving specific files.
   * 
   * @param client Pointer to the client's Socket instance.
   * @param handler Pointer to a FileSystemHandler for reading files.
   * @param request The full request string received from the client.
   */
  static void handleProtocol(Socket * client, FileSystemHandler* handler, std::string request);

  /**
   * @brief Processes HTTP requests (GET or POST).
   * This method parses HTTP headers, interprets the request path,
   * generates an HTML or text response, and sends it back to the client.
   * 
   * @param client Pointer to the client's Socket instance.
   * @param handler Pointer to a FileSystemHandler used for file lookups.
   * @param request The full HTTP request string.
   * @param KeepAlive Indicates whether the connection should be kept alive after the response.
   */
  static void handleHTTP(Socket * client, FileSystemHandler* handler, std::string request, bool KeepAlive);
};

#endif  // REQUEST_HANDLER_HPP
