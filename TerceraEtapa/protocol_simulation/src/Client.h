#ifndef CLIENT_H
#define CLIENT_H

#include "Queue.hpp"
#include <string>
#include <thread>

class Client {
 public:
 
  /**
   * @brief Constructs a Client object.
   * 
   * @param sendQueue Reference to the queue used for sending messages.
   * @param receiveQueue Reference to the queue used for receiving messages.
   */
  Client(Queue<std::string>& sendQueue, Queue<std::string>& receiveQueue);

  /**
   * @brief Starts the client processing loop.
   *
   * This function continuously processes client requests
   * by sending and receiving messages through the queues.
   */
  void clientProcessing();

 private:
  Queue<std::string>& sendQueue;
  Queue<std::string>& receiveQueue;

  /**
   * @brief Sends a request for a drawing.
   * 
   * @param request The request to be sent.
   */
  void requestDrawing(std::string request);

  /**
   * @brief Receives a drawing response.
   * 
   * @return The received drawing as a string (buffer).
   */
  std::string receiveDrawing();

  /**
   * @brief Prints the received response.
   * 
   * @param buffer The response buffer containing the message to print.
   */
  void printResponse(std::string buffer);

  std::string cleanBuffer(std::string& buffer, std::string prefix, std::string suffix);
};

#endif // CLIENT_H