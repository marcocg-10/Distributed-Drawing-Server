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
 **/

#include <sys/socket.h>
#include <arpa/inet.h>		// ntohs, htons
#include <stdexcept>            // runtime_error
#include <cstring>		// memset
#include <netdb.h>			// getaddrinfo, freeaddrinfo
#include <unistd.h>			// close
/*
#include <cstddef>
#include <cstdio>

//#include <sys/types.h>
*/
#include "VSocket.hpp"

void VSocket::BuildSocket( char t, bool IPv6 ){
  // Initialize the necessary parameters to create a socket.
  int socketDomain = IPv6 ? AF_INET6 : AF_INET;
  int socketType = (t == 's') ? SOCK_STREAM : SOCK_DGRAM;
  // int socketProtocol = (t == 's') ? IPPROTO_TCP : IPPROTO_UDP;

  // Set the type of socket to the respective attribute.
  this->type = t;
  // Set whether we will be using IPv6 (true) or IPv4 (false)
  // to the respective attribute.
  this->IPv6 = IPv6;

  this->idSocket = socket(socketDomain, socketType, 0);
  
  if (this->idSocket == -1) {
    throw std::runtime_error("VSocket::BuildSocket: Error creating socket.");
  }

  int opt = 1;
  if (setsockopt(this->idSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    int backupSocket = this->idSocket;
    this->idSocket = -1;  // Prevent `Close()` from trying to close again.
    close(backupSocket);  // Close manually before throwing.
    throw std::runtime_error("VSocket::BuildSocket: setsockopt failed.");
  }
}

void VSocket::BuildSocket( int sockfd ){
  if (sockfd == -1) {
    throw std::runtime_error( "VSocket::BuildSocket, Invalid Socket FD." );
  }

  this->idSocket = sockfd;

  struct sockaddr sockInfo;
  socklen_t sockInfoLen = sizeof(sockInfo);

  // Get domain.
  if (getsockname(sockfd, &sockInfo, &sockInfoLen) == -1) {
    throw std::runtime_error( "VSocket::BuildSocket, Error getting domain." );
  }

  // Assign value to IPv6 after finding domain and find the port.
  if (sockInfo.sa_family == AF_INET6) {  // IPv6
    this->IPv6 = true;
    // Cast sockaddr to IPv6 structure
    struct sockaddr_in6* v6Info = (struct sockaddr_in6*) &sockInfo;
    this->port = ntohs(v6Info->sin6_port);
  } else if (sockInfo.sa_family == AF_INET) {
    this->IPv6 = false;
    // Cast sockaddr to IPv4 structure
    struct sockaddr_in* v4Info = (struct sockaddr_in*) &sockInfo;
    this->port = ntohs(v4Info->sin_port);
  } else {
    throw std::runtime_error( "VSocket::BuildSocket, Unkown domain." );
  }

  // Find socket type Stream or Datagram.
  int socketType = 0;
  socklen_t sockTypeLen = sizeof(socketType);

  if (getsockopt(sockfd, SOL_SOCKET, SO_TYPE, &socketType, &sockTypeLen)
      == -1) {
    throw std::runtime_error( "VSocket::BuildSocket, Could not find socket"
        "type.");
  }

  if (socketType == SOCK_STREAM){
    this->type = 's';
  } else if (socketType == SOCK_DGRAM) {
    this->type = 'd';
  } else {
    throw std::runtime_error( "VSocket::BuildSocket, Unkown socket type." );
  }
}

VSocket::~VSocket() {
  this->Close();
}

void VSocket::Close(){
  if ( -1 == this->idSocket) {
    throw std::runtime_error( "VSocket::Close(), Invalid or closed socket." );
  } else {
    // Provide the socket's file descriptor to close it properly.
    int error = close(this->idSocket);
    if (error == 0) {  // close() returns zero on success.
      this->idSocket = -1;  // Set file descriptor as invalid.
    } else {  // On error, -1 is returned, and errno is set to indicate the error.
       throw std::runtime_error("VSocket::Close(): Error closing socket. "
          + std::string(std::strerror(errno)));
    }  
  }
}

int VSocket::EstablishConnection( const char * hostip, int port ) {
  int error = -1;
  if ( -1 == this->idSocket) {
    throw std::runtime_error("VSocket::EstablishConnection. Cannot establish"
        "connection, invalid socket." );
  } else {
    // Adress info structure that can handle both IPv6 and IPv4.
    struct addrinfo socketInfo, *result, *addressPointer;
    memset(&socketInfo, 0, sizeof(struct addrinfo));

    socketInfo.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
      
    if (this->type == 's') {
       socketInfo.ai_socktype = SOCK_STREAM; /* Stream socket */
    } else {
       socketInfo.ai_socktype = SOCK_DGRAM; /* Datagram socket */
    }

    socketInfo.ai_flags = 0;
    socketInfo.ai_protocol = 0;          /* Any protocol */
   
    if (getaddrinfo(hostip, std::to_string(port).c_str(), &socketInfo,
        &result) != 0) {
      throw( std::runtime_error( "VSocket::DoConnect, getaddrinfo" ));
    }

    for ( addressPointer = result; addressPointer; addressPointer = addressPointer->ai_next ) {
        error = connect(idSocket, addressPointer->ai_addr, addressPointer->ai_addrlen);
      if ( 0 == error ) {
        break;
      }
    }
    if (addressPointer == NULL) {
      throw std::runtime_error("VSocket::EstablishConnection. Could not"
          "connect.");
    }
    freeaddrinfo( result );
  }
  return error; 
}

int VSocket::EstablishConnection( const char *host, const char *service ) {
  int error = -1;
  if ( -1 == this->idSocket) {
    throw std::runtime_error("VSocket::EstablishConnection. Cannot establish"
        "connection, invalid socket." );
  } else {
    // Adress info structure that can handle bith IPv6 and IPv4.
    struct addrinfo socketInfo, *result, *addressPointer;
    memset(&socketInfo, 0, sizeof(struct addrinfo));

    socketInfo.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */

    if (this->type == 's') {
       socketInfo.ai_socktype = SOCK_STREAM; /* Stream socket */
    } else {
       socketInfo.ai_socktype = SOCK_DGRAM; /* Datagram socket */
    }

    socketInfo.ai_flags = 0;
    socketInfo.ai_protocol = 0;          /* Any protocol */

    if (getaddrinfo( host, service, &socketInfo, &result ) != 0) {
      throw( std::runtime_error( "VSocket::DoConnect, getaddrinfo" ));
    }
    for ( addressPointer = result; addressPointer; addressPointer =
        addressPointer->ai_next ) {
      error = connect(idSocket, addressPointer->ai_addr,
          addressPointer->ai_addrlen);
      if ( 0 == error ) {
        break;
      }
    }
    if (addressPointer == NULL) {
      throw std::runtime_error("VSocket::EstablishConnection. Could not"
          "connect.");
    }
    freeaddrinfo( result );
   }
   return error;
}

int VSocket::Bind(int port) {
  if (this->IPv6) {
    struct sockaddr_in6 server_address6;
    memset(&server_address6, 0, sizeof(server_address6));

    server_address6.sin6_family = AF_INET6;
    server_address6.sin6_port = htons(port);
    server_address6.sin6_addr = in6addr_any;

    if (bind(this->idSocket, (struct sockaddr*)&server_address6, sizeof(server_address6)) < 0) {
      this->Close();
      throw std::runtime_error("VSocket::Bind: Error al hacer bind (IPv6)");
    }
  } else {
    struct sockaddr_in server_address4;
    memset(&server_address4, 0, sizeof(server_address4));

    server_address4.sin_family = AF_INET;
    server_address4.sin_port = htons(port);
    server_address4.sin_addr.s_addr = INADDR_ANY;

    if (bind(this->idSocket, (struct sockaddr*)&server_address4, sizeof(server_address4)) < 0) {
      this->Close();
      throw std::runtime_error("VSocket::Bind: Error al hacer bind (IPv4)");
    }
  }

  return EXIT_SUCCESS;
}

int VSocket::MarkPassive( int backlog ) {
  if(backlog < 0) {
    this->Close();
    throw std::runtime_error( "VSocket::MarkPassive(). Invalid backlog");
  }

  int error = listen(this->idSocket, backlog);

  if (error == -1){
    this->Close();
    throw std::runtime_error( "VSocket::MarkPassive(). Could not mark as" 
        "passive."); 
  }

  return error;
}

int VSocket::WaitForConnection( void ) {
  // Accept a connection without getting client's info.
  int newConnectedSocket = accept(this->idSocket, nullptr, nullptr);

  if (newConnectedSocket == -1) {
    this->Close();
    throw std::runtime_error( "VSocket::WaitForConnection(). Could not accept" 
        "connection.");
  }
  
  return newConnectedSocket;
}

int VSocket::Shutdown( int mode ) {
  int error = shutdown(this->idSocket, mode);

  if (error == -1) {
    throw std::runtime_error( "VSocket::Shutdown(). Could not shut down");
  }
  
  return error;
}

size_t VSocket::sendTo( const void * buffer, size_t size, void * addr ) {
  struct sockaddr_in* destination = (struct sockaddr_in*)addr;

  ssize_t bytesSent = sendto(this->idSocket, buffer, size, 0,
      (struct sockaddr*) destination, sizeof(*destination));

  if (bytesSent < 0){
    throw std::runtime_error( "VSocket::sendTo(). Could not send data." ); 
  }

  return bytesSent;
}

size_t VSocket::recvFrom( void * buffer, size_t size, void * addr ) {
  struct sockaddr_in* origin = (struct sockaddr_in*)addr;
  socklen_t originLength = sizeof(*origin);

  ssize_t bytesReceived = recvfrom(this->idSocket, buffer, size, 0,
      (struct sockaddr*) origin, &originLength);

  if (bytesReceived < 0){
      throw std::runtime_error( "VSocket::sendTo(). Could not send data." ); 
  }

  return bytesReceived;
}