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
  // Before receiving requests, the fork needs to establish a TCP connection
  // to the server, so it first sends out a UDP announcement
  std::string udpAnnouncement = "BEGIN/ON/TENEDOR/END";
  serverSendQueue.enqueue(udpAnnouncement);

  // Wait to acknowledge/detect a server to establish a connection.
  acceptServerConnection();

  // Request the server's object list.
  // BEGIN/OBJECTS/END
  std::string objectRequestMsg = "BEGIN/OBJECTS/END";
  serverSendQueue.enqueue(objectRequestMsg);
  // Receive the server's object list and store in index field.
  while (true) {
    std::string object = serverReceiveQueue.dequeue();
    // The server's object list is terminated with "", so that is the stop
    // condition.
    if (object == "/END") {
      break;
    }else if (object == "BEGIN/OK/") {
      continue;
    } else if (object != "index.txt") {
      this->index.push_back("aArt/Disk-01/" + object);
    }  else {
      this->index.push_back("aArt/" + object);
    }
  }

  std::cout << "Lista de objetos recibida por fork: ";
  for (std::size_t i = 0; i < this->index.size(); ++i) {
    std::cout << this->index[i] << " ";
  }
  std::cout << std::endl;

  bool receivingRequests = true;
  // While the buffer is not empty, the fork receives requests from the client,
  // connects to server, so it sends the buffer, receives a response and responds to client.
  while (receivingRequests) {
    bool found = false;
    std::string buffer = listenForConnection();
    std::string response = cleanBuffer(buffer, "BEGIN/GET/", "/END");
    for (std::size_t i = 0; i < this->index.size(); ++i) {
      // If the figure is found in the fork's list.
      if (this->index[i] == response) {
        std::cout << "Request de cliente encontrado en índice de fork, mandando request a server: " <<
            "BEGIN/GET/" << response << "/END\n";
        std::string request = "BEGIN/GET/" + response + "/END";
        connectToServer(request);
        buffer = receiveFromServer();
        sendToClient(buffer);
        found = true;
        break;
      }
    }
    // If the request is not in the fork's index, no need to forward it to server.
    if (!found && !buffer.empty()) {
      std::cout << "Request del cliente no encontrado en índice de fork, mandando respuesta directa.\n";
      sendQueue.enqueue("BEGIN/ERROR/201/El dibujo solicitado no fue encontrado/END");
    }

    if (buffer.empty()) {
      // Send stop condition to server.
      serverSendQueue.enqueue(buffer);
      receivingRequests = false;
    }
  }
  std::cout << "FORK DEATH\n";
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

/**
 * @brief Accept a TCP connection from a fork.
 */
void Fork::acceptServerConnection() {
  // Receive the Server's UDP announcement and simulate the establishment of a
  // TCP connection to the server.
  std::string serverResponse = serverReceiveQueue.dequeue();
  std::cout << "Fork recibe anuncio UDP de servidor: " << serverResponse << "\n";
}


std::string Fork::cleanBuffer(std::string& buffer, std::string prefix, std::string suffix) {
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