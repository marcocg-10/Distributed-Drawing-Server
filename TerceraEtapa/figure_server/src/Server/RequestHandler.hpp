#ifndef REQUEST_HANDLER_HPP
#define REQUEST_HANDLER_HPP

#include "FileSystemHandler.hpp"
#include "Socket.hpp"

class RequestHandler {
 public:
  /**
   * @brief Principal method for handling client socket and requests. 
   * 
   * @param client Client socket file descriptor.
   * @param handler File system handler.
   */
  static void handle(int client, FileSystemHandler* handler);
  
  /**
   * @brief Method for managing client requests according to protocol.
   * Removes prefix and suffix from requests to manage file system requests.
   * 
   * @param client Client socket file descriptor.
   * @param handler File system handler.
   * @param request Client request.
   */
  static void handleProtocol(Socket * client, FileSystemHandler* handler, std::string request);
  
  /**
   * @brief Method for determining wheter a request is done from a browser
   * or not.
   * 
   * @param request Client request string.
   * @return bool If request es done from browser return true, false otherwise
   */
  static bool isBrowserRequest(const std::string& request);
  
  /**
   * @brief Method that manages HTTP format for client requests.
   * 
   * @param client Client socket file descriptor.
   * @param handler File system handler.
   * @param request Client request. 
   * @param KeepAlive bool that indicates whether the connection is keep alive
   * or not.
   */
  static void handleHTTP(Socket * client, FileSystemHandler* handler, std::string request, bool KeepAlive);
};

#endif
