/**
  *  Universidad de Costa Rica
  *  ECCI
  *  CI0123 Proyecto integrador de redes y sistemas operativos
  *  2025-i
  *  Grupos: 1 y 3
  *
  *  ******   Socket class implementation
  *
  * (Fedora version)
  *
 **/

#include <sys/socket.h>         // sockaddr_in
#include <arpa/inet.h>          // ntohs
#include <unistd.h>		// write, read
#include <cstring>
#include <stdexcept>
#include <stdio.h>		// printf

#include "Socket.hpp"		// Derived class

Socket::Socket( char t, bool IPv6 ){
  this->BuildSocket( t, IPv6 );      // Call base class constructor
}

Socket::Socket( int sockfd ){
  this->BuildSocket( sockfd );      // Call base class constructor  
}

Socket::~Socket() {

}

int Socket::MakeConnection( const char * hostip, int port ) {

  return this->EstablishConnection( hostip, port );
}

int Socket::MakeConnection( const char *host, const char *service ) {

  return this->EstablishConnection( host, service );

}

size_t Socket::Read( void * buffer, size_t size ) {
  if (this->idSocket == -1) {
    throw std::runtime_error("VSocket::Read(), Invalid socket or closed socket.");
  }

  ssize_t bytesRead = read(this->idSocket, buffer, size);

  // On error, -1 is returned, and errno is set to indicate the error.
  if (bytesRead == -1) {
    throw std::runtime_error("VSocket::Read(), Error reading from socket");
  }

  return bytesRead;
}

size_t Socket::Write( const void * buffer, size_t size ) {
  if (this->idSocket == -1) {
    throw std::runtime_error("VSocket::Write(), Invalid socket or closed socket.");
  }

  ssize_t bytesWritten = write(this->idSocket, buffer, size);

  // On error, -1 is returned, and errno is set to indicate the error.
  if (bytesWritten == -1) {
    throw std::runtime_error("VSocket::Write(), Error writing to socket.");
  }

  return bytesWritten;
}

size_t Socket::Write( const char * text ) {
  return Write(text, strlen(text));
}

VSocket * Socket::AcceptConnection(){
  int id;
  VSocket * peer;

  id = this->WaitForConnection();

  peer = new Socket( id );

  return peer;
}

