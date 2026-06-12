/**
 *  Universidad de Costa Rica
 *  ECCI
 *  CI0123 Proyecto integrador de redes y sistemas operativos
 *  2025-i
 *  Grupos: 1 y 3
 *
 ****** VSocket base class implementation
 *
 * (Fedora version)
 *
 */

#include <sys/socket.h>
#include <arpa/inet.h>  // ntohs, htons
#include <stdexcept>  // runtime_error
#include <cstring>  // memset
#include <netdb.h>  // getaddrinfo, freeaddrinfo
#include <unistd.h>  // close
/*
#include <cstddef>
#include <cstdio>

#include <sys/types.h>
*/
#include "VSocket.h"

void VSocket::BuildSocket( char t, bool IPv6 ){

  this->type = t;
  this->IPv6 = IPv6;

  int domain = IPv6 ? AF_INET6 : AF_INET;
  int socketType = (t == 's') ? SOCK_STREAM : SOCK_DGRAM;

  this->idSocket = socket(domain, socketType, 0);

  if (this->idSocket == -1) {
    throw std::runtime_error( "VSocket::BuildSocket: Failed to create socket" );
  }

}

VSocket::~VSocket() {

  this->Close();

}

void VSocket::Close(){
  if (this->idSocket != -1) {
    if (close(this->idSocket) == -1) {
      throw std::runtime_error( "VSocket::Close: Failed to close socket" );
    }
    this->idSocket = -1;
  }
}

int VSocket::EstablishConnection(const char *host, int port) {
  struct addrinfo hints{}, *addressResults, *addressIterator;
  int status;
  char portString[6];

  // convert port to string
  snprintf(portString, sizeof(portString), "%d", port);

  // set the address family and socket type
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = this->IPv6 ? AF_INET6 : AF_INET;
  hints.ai_socktype = (this->type == 's') ? SOCK_STREAM : SOCK_DGRAM;

  // get address information based on host and port
  if ((status = getaddrinfo(host, portString, &hints, &addressResults)) != 0) {
    throw std::runtime_error(std::string("VSocket::EstablishConnection: getaddrinfo failed: ") + gai_strerror(status));
  }

  // try connecting to the address returned by getaddrinfo
  for (addressIterator = addressResults; addressIterator != nullptr; addressIterator = addressIterator->ai_next) {
    if (connect(this->idSocket, addressIterator->ai_addr, addressIterator->ai_addrlen) == 0) {
      freeaddrinfo(addressResults);  // free address information after successful connection
      return EXIT_SUCCESS;
    }
  }

  // free address information if connection failed
  freeaddrinfo(addressResults);
  throw std::runtime_error("VSocket::EstablishConnection: Failed to connect");
}

int VSocket::EstablishConnection(const char *host, const char *service) {
  struct addrinfo hints{}, *addressResults, *addressIterator;
  int status;

  // set the address family and socket type
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = this->IPv6 ? AF_INET6 : AF_INET;
  hints.ai_socktype = (this->type == 's') ? SOCK_STREAM : SOCK_DGRAM;

  // get address information based on host and service
  if ((status = getaddrinfo(host, service, &hints, &addressResults)) != 0) {
    throw std::runtime_error(std::string("VSocket::EstablishConnection: getaddrinfo failed: ") + gai_strerror(status));
  }

  // try connecting to the address returned by getaddrinfo
  for (addressIterator = addressResults; addressIterator != nullptr; addressIterator = addressIterator->ai_next) {
    if (connect(this->idSocket, addressIterator->ai_addr, addressIterator->ai_addrlen) == 0) {
      freeaddrinfo(addressResults);  // free address information after successful connection
      return EXIT_SUCCESS;
    }
  }

  // free address information if connection failed
  freeaddrinfo(addressResults);
  throw std::runtime_error("VSocket::EstablishConnection: Failed to connect");
}

int VSocket::Bind( int port ) {
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));

  server_address.sin_family = this->IPv6 ? AF_INET6 : AF_INET;
  server_address.sin_port = htons(port);

  if (bind(this->idSocket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
    throw std::runtime_error( "VSocket::Bind: Error al hacer bind" );
  }

  return EXIT_SUCCESS;
}

size_t VSocket::sendTo( const void * buffer, size_t size, void * addr ) {
  struct sockaddr_in * destination_address = (struct sockaddr_in *) addr;

  ssize_t bytes_sent = sendto(this->idSocket, buffer, size, 0,
      (struct sockaddr *) destination_address, sizeof(*destination_address));

  if (bytes_sent < 0) {
    throw std::runtime_error( "VSocket::sendTo: Error al enviar el mensaje" );
  }

  return bytes_sent;
}

size_t VSocket::recvFrom( void * buffer, size_t size, void * addr ) {
  struct sockaddr_in * source_address = (struct sockaddr_in *) addr;
  socklen_t address_length = sizeof(*source_address);

  ssize_t bytes_received = recvfrom(this->idSocket, buffer, size, 0,
      (struct sockaddr *) source_address, &address_length);

  if (bytes_received < 0) {
    throw std::runtime_error( "VSocket::recvFrom: Error al recibir el mensaje" );
  }

  return bytes_received;

}
