#include "Client.h"
#include <iostream>
#include <limits>

Client::Client(Queue<std::string>& sendQueue, Queue<std::string>& receiveQueue)
    : sendQueue(sendQueue), receiveQueue(receiveQueue) {}

void Client::clientProcessing() {
  std::string buffer;

  // Request index to user.
  std::cout << "Haz el request del index para poder ver la lista de dibujos." << std::endl;
  while (true) {
    std::getline(std::cin, buffer);
    if (!buffer.empty()) break;
    std::cout << "Entrada inválida. Por favor, ingresa un request válido: ";
  }

  // Enqueue request user typed or send to fork.
  sendQueue.enqueue(buffer);

  std::cout << "\nThe client is requesting the index. (first connectToServer)\n";

  // Dequeue response sent from fork this will have the aart index.
  buffer = receiveQueue.dequeue();
  printResponse(buffer);

  bool clientRequesting = true;
  while (clientRequesting) {
    std::cout << "¿Cuál aArt quieres ver?" << std::endl;
    // Asks user to write on the console, which animal they would like to see.
    // Only gets out of loop when it receives a valid request.
    while (true) {
      std::getline(std::cin, buffer);
      if (!buffer.empty()) break;
      std::cout << "Entrada inválida. Por favor, ingresa un nombre de dibujo válido: ";
    }

    // Request drawing to fork for it to ask the server.
    requestDrawing(buffer);

    // Receive response from fork.
    std::string buffer = receiveDrawing();
    printResponse(buffer);

    std::cout << "Si quieres ver otro dibujo presiona 1, sino presiona 0: ";
    int choice;

    // Asks user if they would like to continue requesting info.
    while (true) {
      std::cin >> choice;
      if (std::cin.fail() || (choice != 0 && choice != 1)) {
        std::cin.clear();  
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  
        std::cout << "Entrada inválida. Si quieres ver otro dibujo presiona 1, sino presiona 0:  ";
      } else {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  
        break;
      }
    }

    clientRequesting = (choice == 1);
  }
  buffer = "";
  sendQueue.enqueue(buffer);
}

void Client::requestDrawing(std::string buffer) {
  sendQueue.enqueue(buffer);

  std::cout << "\nThe client is requesting a drawing. (requestDrawing(server, request, buffer))\n";
}

std::string Client::receiveDrawing() {
  std::cout << "\nThe client is receiving a response from the server. (receiveDrawing(server, buffer))\n";

  return receiveQueue.dequeue();
}

void Client::printResponse(std::string buffer) {
  std::cout << buffer << std::endl;
}