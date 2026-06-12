#include "Fork.h"
#include <iostream>
#include <chrono>
#include <thread>

// Constructor
Fork::Fork(Queue<std::string>& sendQueue, Queue<std::string>& receiveQueue,
    Queue<std::string>& serverSendQueue, Queue<std::string>& serverReceiveQueue)
    : sendQueue(sendQueue), receiveQueue(receiveQueue),
    serverSendQueue(serverSendQueue), serverReceiveQueue(serverReceiveQueue) {}

void Fork::forkProcessing() {
  bool receivingRequests = true;
  // While the buffer is not empty, the fork receives requests from the client,
  // connects to server, so it sends the buffer, receives a response and responds to client.
  while (receivingRequests) {
    std::string buffer = listenForConnection();
    connectToServer(buffer);
    buffer = receiveFromServer();
    sendToClient(buffer);
    if (buffer.empty()) {
      receivingRequests = false;
    }
  }
}

std::string Fork::listenForConnection() {
  std::cout << "\nReceiving connections from the client.\n";
  return receiveQueue.dequeue();
}

void Fork::connectToServer(std::string buffer) {
  serverSendQueue.enqueue(buffer);

  std::cout << "\nConnnecting to the server / Waiting for it to be active / Sending request.\n";
}

std::string Fork::receiveFromServer() {
  std::cout << "\nReceiving response from server\n";
  return serverReceiveQueue.dequeue();
}

void Fork::sendToClient(std::string buffer) {
  sendQueue.enqueue(buffer);
  std::cout << "\nSending response from the server to the client.\n";
}