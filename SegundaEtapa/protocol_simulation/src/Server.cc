#include "Server.h"
#include <iostream>
#include <fstream>
#include <sstream>

Server::Server(Queue<std::string>& sendQueue, Queue<std::string>& receiveQueue)
    : sendQueue(sendQueue), receiveQueue(receiveQueue) {
  artFiles = {"cat.txt", "shrek.txt", "spiderman.txt", "web.txt", "index.txt"};
}

void Server::serverProcessing() {
  // Send UDP availability message to forks.
  // For this simulation the UDP message shall be passed directly through a
  // representative queue to the fork. The data featured on the announcement
  // is also representative.
  std::string udpAnnouncement = "BEGIN/ON/SERVIDOR/192.168.1.10/8080/END";
  sendQueue.enqueue(udpAnnouncement);

  // Once the UDP announcement is sent, wait for a fork to respond to establish
  // a TCP connection for communications.
  acceptForkConnection();

  // Once a connection is established, the fork will send a BEGIN/OBJECTS/END
  // message to receive the server's object list.
  std::string forkObjectsMsg = receiveQueue.dequeue();
  std::cout << "Servidor recibe request de objetos de fork: " << forkObjectsMsg << "\n";
  // Send this->artFiles'
  sendObjectList();


  // Now that communication with the fork has been established, prepare to
  // receive requests.
  bool receivingRequests = true;
  // Receives request while they are not empty.
  while (receivingRequests) {
    // Receives request from fork.
    std::string buffer = receiveRequest();

    if (buffer.empty()) {
      sendQueue.enqueue(buffer);
      receivingRequests = false;
      continue;
    }

    std::string drawing = cleanBuffer(buffer, "BEGIN/GET/", "/END");
    // Looks for the file that the fork requested.
    std::string art = readFromFile(drawing);


    // Stop condition.
    if (art.empty()) {
      art = "BEGIN/ERROR/201/El dibujo solicitado no fue encontrado/END";
    } else {
      art = "BEGIN/OK/\n" + art + "\n/END";
    }
    
    // Sends a message if it was not found, or the ascii art otherwise.
    sendQueue.enqueue(art);

    std::cout << "\nSending response to the fork.\n";
  }
  // Simulate shutdown procedure, send UDP OFF message.
  std::string shutdownMsg = "BEGIN/OFF/SERVIDOR/192.168.1.10/8080/END";
  sendQueue.enqueue(shutdownMsg);
  std::cout << "SERVER DEATH\n";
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

void Server::acceptForkConnection() {
  // Wait for fork to detect presence and establish a TCP connection, in this
  // simulation, that process is to be determined via queues.
  std::string forkResponse = receiveQueue.dequeue();
  std::cout << "Servidor recibe anuncio UDP de fork: " << forkResponse << "\n";
}

void Server::sendObjectList() {
  // enqueue all of artFiles' elements for fork to receive.
  sendQueue.enqueue("BEGIN/OK/");
  for(std::size_t i = 0; i < this->artFiles.size(); ++i) {
    sendQueue.enqueue(this->artFiles[i]);
  }
  sendQueue.enqueue("/END");
  std::cout << "Servidor le mandó su lista de objetos a fork" << std::endl;
}

std::string Server::cleanBuffer(std::string& buffer, std::string prefix, std::string suffix) {
  std::string msg(buffer);
  std::string response;
    if (msg.rfind(prefix, 0) == 0 && msg.size() >= prefix.size() + suffix.size() &&
        msg.substr(msg.size() - suffix.size()) == suffix) {
      response = msg.substr(prefix.size(), msg.size() - prefix.size() - suffix.size());
    } else {
      response = msg;
    }
  return response;
}