#ifndef SERVER_H
#define SERVER_H

#include "Queue.hpp"
#include <string>
#include <thread>

class Server {
 public:

  /**
   * @brief Constructs a Server object.
   * 
   * @param sendQueue Reference to the queue used for sending messages to clients.
   * @param receiveQueue Reference to the queue used for receiving messages from clients.
   */
  Server(Queue<std::string>& sendQueue, Queue<std::string>& receiveQueue);

  /**
   * @brief Starts the server processing loop.
   *
   * This function continuously listens for client requests,
   * processes them, and sends responses accordingly.
   */
  void serverProcessing();

 private:
  Queue<std::string>& sendQueue;
  Queue<std::string>& receiveQueue;

  std::vector<std::string> artFiles;

  /**
   * @brief Receives a request from a client.
   * @return The received request as a string.
   */
  std::string receiveRequest();

  /**
   * @brief Accept a TCP connection from a fork.
   */
  void acceptForkConnection();

  /**
   * @brief Reads the content of a file.
   * 
   * @param filename The name of the file to be read.
   * 
   * @return The content of the file as a string.
   */
  std::string readFromFile(const std::string& filename);

  /**
   * @brief Sends the server's object list to the fork.
   */
  void sendObjectList();
  std::string cleanBuffer(std::string& buffer, std::string prefix, std::string suffix);
};

#endif // SERVER_H
