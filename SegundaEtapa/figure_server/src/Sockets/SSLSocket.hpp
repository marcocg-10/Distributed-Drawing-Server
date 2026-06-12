/**
  *  Universidad de Costa Rica
  *  ECCI
  *  CI0123 Proyecto integrador de redes y sistemas operativos
  *  2025-i
  *  Grupos: 1 y 3
  *
  *   SSL Socket class interface
  *
  * (Fedora version)
  *
 **/

#ifndef SSLSocket_h
#define SSLSocket_h

#include "VSocket.hpp"

/**
* @class SSLSocket
* @brief Class for secure SSL/TLS socket communication.
* 
* This class provides methods for establishing SSL/TLS connections,
* reading and writing data securely, and managing the SSL context and certificates.
* It can function as both a client and a server socket with SSL encryption.
*/
class SSLSocket : public VSocket {
  
 public:

  /**
  * @brief Constructor for the client SSL socket.
  * 
  * @param IPv6 Flag indicating whether to use IPv6 (default is false).
  */
  SSLSocket( bool IPv6 = false );

  /**
  * @brief Constructor for the server SSL socket.
  * 
  * @param certFile The file path to the server certificate.
  * @param keyFile The file path to the server private key.
  * @param IPv6 Flag indicating whether to use IPv6 (default is false).
  */
  SSLSocket( char *certFile, char *keyFile, bool IPv6 = false );

  /**
  * @brief Constructor with a specific port number.
  * 
  * @param port The port number to associate with the socket.
  */
  SSLSocket( int port );

  /**
  * @brief Destructor for the SSLSocket class.
  * 
  * Cleans up SSL resources and closes the SSL socket.
  */
  ~SSLSocket();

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
  * @brief Write data to the SSL socket.
  * 
  * @param data A pointer to the null-terminated string to write.
  * @return The number of bytes successfully written.
  */
  size_t Write( const char *data );

  /**
  * @brief Write data to the SSL socket.
  * 
  * @param buffer A pointer to the buffer containing data to write.
  * @param size The size of the buffer.
  * @return The number of bytes successfully written.
  */
  size_t Write( const void *buffer, size_t size );

  /**
  * @brief Read data from the SSL socket.
  * 
  * @param buffer A pointer to the buffer to store the read data.
  * @param size The size of the buffer.
  * @return The number of bytes successfully read.
  */
  size_t Read( void *buffer, size_t size );

  /**
  * @brief Show the SSL certificates.
  * 
  * This method displays the SSL certificate information for the connection.
  */
  void ShowCerts();

  /**
  * @brief Get the current cipher being used for the connection.
  * 
  * @return A string representing the cipher in use.
  */
  const char * GetCipher();

  /**
  * @brief Accept an incoming SSL/TLS connection (client side).
  * 
  * @return A pointer to a new SSLSocket object representing the accepted connection.
  */
  SSLSocket* Accept();

  /**
  * @brief Accept an incoming connection (abstracted from VSocket).
  * 
  * @return A pointer to a new VSocket object representing the accepted connection.
  */
  VSocket* AcceptConnection();

  /**
  * @brief Copy SSL context from another SSLSocket.
  * 
  * @param sslSocket A pointer to the SSLSocket to copy from.
  */
  void CopyContext( SSLSocket *sslSocket );

  /**
  * @brief Initialize the server SSL context.
  * 
  * This method sets up the necessary server-side SSL context, loading the required certificates.
  */
  void InitServerContext();

  /**
  * @brief Initialize the server with the specified certificate and key files.
  * 
  * @param certFile The file path to the server certificate.
  * @param keyFile The file path to the server private key.
  */
  void InitServer( const char *certFile, const char *keyFile );

private:

  /**
  * @brief Initialize the SSL context.
  * 
  * @param isServer Flag indicating whether the context is for a server (default is false).
  */
  void Init( bool isServer = false );

  /**
  * @brief Initialize the SSL context with specific configurations.
  * 
  * @param isServer Flag indicating whether the context is for a server.
  */
  void InitContext( bool isServer );

  /**
  * @brief Load the server certificates.
  * 
  * @param certFile The file path to the server certificate.
  * @param keyFile The file path to the server private key.
  */
  void LoadCertificates( const char *certFile, const char *keyFile );

  // Instance variables
  void *SSLContext; ///< The SSL context.
  void *SSLStruct;  ///< The SSL BIO (Basic Input/Output) structure.
};

#endif // SSLSocket_h
