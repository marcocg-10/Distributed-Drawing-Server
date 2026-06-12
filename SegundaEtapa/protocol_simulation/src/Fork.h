#ifndef FORK_H
#define FORK_H

#include "Queue.hpp"
#include <string>
#include <thread>

class Fork {
 public:

  /**
   * @brief Constructs a Fork object.
   * 
   * @param sendQueue Reference to the queue used for sending messages to the client.
   * @param receiveQueue Reference to the queue used for receiving messages from the client.
   * @param serverSendQueue Reference to the queue used for sending messages to the server.
   * @param serverReceiveQueue Reference to the queue used for receiving messages from the server.
   */
  Fork(Queue<std::string>& sendQueue, Queue<std::string>& receiveQueue,
      Queue<std::string>& serverSendQueue, Queue<std::string>& serverReceiveQueue);

  /**
   * @brief Starts the fork processing loop.
   *
   * This function continuously listens for client connections,
   * forwards requests to the server, and relays responses back to the client.
   */
  void forkProcessing();

 private:
  Queue<std::string>& sendQueue;
  Queue<std::string>& receiveQueue;
  Queue<std::string>& serverSendQueue;
  Queue<std::string>& serverReceiveQueue;
  std::vector<std::string> index;

  /**
   * @brief Listens for incoming client connections.
   * @return The received connection request as a string.
   */
  std::string listenForConnection();

  /**
   * @brief Establishes a connection to the server.
   * @param buffer The connection request or message to send.
   */
  void connectToServer(std::string buffer);
  
  /**
   * @brief Receives a message from the server.
   * @return The received message as a string.
   */
  std::string receiveFromServer();

  /**
   * @brief Sends a response to the client.
   * 
   * @param buffer The response message to send.
   */
  void sendToClient(std::string buffer);

  /**
   * @brief Accept a TCP connection from a server.
   */
  void acceptServerConnection();

  std::string cleanBuffer(std::string& buffer, std::string prefix, std::string suffix);
};

#endif // FORK_H