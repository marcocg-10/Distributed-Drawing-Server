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
 */

#include <sys/socket.h>  // sockaddr_in
#include <arpa/inet.h>  // ntohs
#include <unistd.h>  // write, read
#include <cstring>
#include <stdexcept>
#include <stdio.h>  // printf
#include <regex>  // printf

#include "Socket.h"  // Derived class
  
Socket::Socket( char t, bool IPv6 ){

  this->BuildSocket( t, IPv6 );  // Call base class constructor

}

Socket::~Socket() {
  this->Close();
}
  
int Socket::MakeConnection( const char * hostip, int port ) {

  return this->EstablishConnection( hostip, port );

}
  
int Socket::MakeConnection( const char *host, const char *service ) {

  return this->EstablishConnection( host, service );

}

size_t Socket::Read( void * buffer, size_t size ) {

  ssize_t bytesRead = read(this->idSocket, buffer, size);

  if (bytesRead < 0) {
    throw std::runtime_error("SSLSocket::Read: SSL read failed");
  }

  std::string content((const char*)buffer, bytesRead);

  std::regex tagRegex("<[^>]+>");
  std::string cleanedContent = std::regex_replace(content, tagRegex, "");

  size_t cleanedSize = cleanedContent.size();
  if (cleanedSize > size - 1) {
    cleanedSize = size - 1;
  }
  memcpy(buffer, cleanedContent.c_str(), cleanedSize);
  ((char*)buffer)[cleanedSize] = '\0';

  return cleanedSize;
}

size_t Socket::Write( const void * buffer, size_t size ) {

  ssize_t bytesWritten = write(this->idSocket, buffer, size);

  if (bytesWritten == -1) {
    throw std::runtime_error( "Socket::Read( void *, size_t )");
  }

  return static_cast<size_t>(bytesWritten);
}

size_t Socket::Write( const char * text ) {

  return this->Write(static_cast<const void *>(text), strlen(text));

}
