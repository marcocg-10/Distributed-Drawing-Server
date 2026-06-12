#include "Client.h"
#include "Fork.h"
#include "Server.h"
#include "Queue.hpp"
#include <iostream>
#include <thread>

int main() {
  Queue<std::string> clientSendQueue(10);
  Queue<std::string> clientReceiveQueue(10);
  Queue<std::string> serverSendQueue(10);
  Queue<std::string> serverReceiveQueue(10);

  Client client(clientSendQueue, clientReceiveQueue);
  Fork fork(clientReceiveQueue, clientSendQueue, serverReceiveQueue, serverSendQueue);
  Server server(serverSendQueue, serverReceiveQueue);

  std::thread clientThread(&Client::clientProcessing, &client);
  std::thread forkThread(&Fork::forkProcessing, &fork);
  std::thread serverThread(&Server::serverProcessing, &server);

  clientThread.join();
  forkThread.join();
  serverThread.join();

  return 0;
}
