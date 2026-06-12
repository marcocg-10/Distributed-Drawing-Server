#include "RemoteServer.hpp"

RemoteServer::RemoteServer(Socket * socket, const std::string& ip, int port)
    : socket(socket), ip(ip), port(port) {}

Socket * RemoteServer::getSocket() const {
  return socket;
}
std::string RemoteServer::getIP() const {
  return ip;
}
int RemoteServer::getPort() const {
  return port;
}

void RemoteServer::setObjects(const std::vector<std::string>& objs) {
  objects = objs;
}

const std::vector<std::string>& RemoteServer::getObjects() const {
  return objects;
}
