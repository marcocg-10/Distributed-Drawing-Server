/**
  *  Universidad de Costa Rica
  *  ECCI
  *  CI0123 Proyecto integrador de redes y sistemas operativos
  *  2025-i
  *  Grupos: 1 y 3
  *
  ****** Socket class interface
  *
  * (Fedora version)
  *
 **/

#ifndef Socket_h
#define Socket_h

#include "VSocket.hpp"

/**
* @class Socket
* @brief Class for handling basic socket operations.
* 
* This class provides methods for establishing connections, reading and writing data,
* and accepting incoming connections. It inherits from the VSocket class, extending its
* functionality for both client-side and server-side operations.
*/
class Socket : public VSocket {

 public:

  /**
  * @brief Constructor for the socket.
  * 
  * @param type The type of the socket (e.g., stream, datagram).
  * @param IPv6 Flag indicating whether to use IPv6 (default is false).
  */
  Socket( char type, bool IPv6 = false );
  
  /**
  * @brief Constructor for the socket with an existing file descriptor.
  * 
  * @param sockfd The existing socket file descriptor.
  */
  Socket( int sockfd );
  
  /**
  * @brief Destructor for the Socket class.
  * 
  * This method cleans up socket resources when the object is destroyed.
  */
  ~Socket();
  
  /**
  * @brief Establish a connection to a remote server by IP address and port.
  * 
  * @param ip The IP address of the remote server.
  * @param port The port number to connect to.
  * @return A status code indicating success or failure.
  */
  int MakeConnection( const char *ip, int port );
  
  /**
  * @brief Establish a connection to a remote server by hostname and port.
  * 
  * @param hostname The hostname of the remote server.
  * @param port The port number to connect to.
  * @return A status code indicating success or failure.
  */
  int MakeConnection( const char *hostname, const char *port );
  
  /**
  * @brief Read data from the socket.
  * 
  * @param buffer A pointer to the buffer to store the read data.
  * @param size The size of the buffer.
  * @return The number of bytes successfully read.
  */
  size_t Read( void *buffer, size_t size );
  
  /**
  * @brief Write data to the socket.
  * 
  * @param buffer A pointer to the buffer containing data to write.
  * @param size The size of the buffer.
  * @return The number of bytes successfully written.
  */
  size_t Write( const void *buffer, size_t size );
  
  /**
  * @brief Write a string to the socket.
  * 
  * @param data A pointer to the null-terminated string.
  * @return The number of bytes successfully written.
  */
  size_t Write( const char *data );
  
  /**
  * @brief Accept an incoming connection.
  * 
  * @return A pointer to a new VSocket object representing the accepted connection.
  */
  VSocket * AcceptConnection();

 protected:

};

#endif // Socket_h