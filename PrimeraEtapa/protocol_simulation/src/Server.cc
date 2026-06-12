#include "Server.h"
#include <iostream>
#include <fstream>
#include <sstream>

Server::Server(Queue<std::string>& sendQueue, Queue<std::string>& receiveQueue)
    : sendQueue(sendQueue), receiveQueue(receiveQueue) {
  artFiles = {"cat.txt", "shrek.txt", "spiderman.txt", "web.txt"};
}

void Server::serverProcessing() {
  bool receivingRequests = true;
  // Receives request while they are not empty.
  while (receivingRequests) {
    // Receives request from fork.
    std::string buffer = receiveRequest();

    if (buffer.empty()) {
      sendQueue.enqueue(buffer);
      receivingRequests = false;
    }

    // Looks for the file that the fork requested.
    std::string art = readFromFile(buffer);


    if (art.empty()) {
      art = "ASCII art file not found!";
    }
    
    // Sends a message if it was not found, or the ascii art otherwise.
    sendQueue.enqueue(art);

    std::cout << "\nSending response to the fork.\n";
  }
}

std::string Server::receiveRequest() {
  std::cout << "\nReceiving request from the fork (receiveRequest(request, buffer)).\n";
  return receiveQueue.dequeue();
}

std::string Server::readFromFile(const std::string& filename) {
  std::ifstream file(filename);
  // If the file requested is not valid, or does not exist, the server returns an
  // empty string.
  if (!file.is_open()) {
    std::cerr << "Error: File " << filename << " was not found." << std::endl;
    return "";
  }

  // If the request is valid, the function returns a buffer with the info found 
  // on the file.
  std::stringstream buffer;
  buffer << file.rdbuf();
  return buffer.str();
}