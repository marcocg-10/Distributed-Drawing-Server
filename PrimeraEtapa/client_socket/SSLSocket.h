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
 */

#ifndef SSLSocket_h
#define SSLSocket_h

#include "VSocket.h"


class SSLSocket : public VSocket {
 
 public:
  /**
   *  Class constructor
   *     use base class
   *
   *  @param     char t: socket type to define
   *     's' for stream
   *     'd' for datagram
   *  @param     bool ipv6: if we need a IPv6 socket
   *
   */
  SSLSocket( bool IPv6 = false );

  /**
   *  Class constructor
   *     use base class
   *
   *  @param     char t: socket type to define
   *     's' for stream
   *     'd' for datagram
   *  @param     bool IPv6: if we need a IPv6 socket
   *
   */
  SSLSocket( char *, char *, bool = false );		// For server connections

  /**
   *  Class constructor
   *
   *  @param     int id: socket descriptor
   *
   */
  SSLSocket( int );

  /**
   * Class destructor
   *
   */
  ~SSLSocket();

  /**
   *  Connect
   *     use SSL_connect to establish a secure conection
   *
   *  Create a SSL connection
   *
   *  @param	char * hostName, host name
   *  @param	int port, service number
   *
   */
  int MakeConnection( const char *, int );

  /**
   *  Connect
   *     use SSL_connect to establish a secure conection
   *
   *  Create a SSL connection
   *
   *  @param	char * hostName, host name
   *  @param	char * service, service name
   *
   */
  int MakeConnection( const char *, const char * );

  /**
   *  Write
   *     use SSL_write to write data to an encrypted channel
   *
   *  @param	void * buffer to store data read
   *  @param	size_t size, buffer's capacity
   *
   *  @return	size_t byte quantity written
   *
   *  Writes data to a secure channel
   *
   */
  size_t Write( const char * );

  /**
   *  Write
   *     use SSL_write to write data to an encrypted channel
   *
   *  @param	void * buffer to store data read
   *  @param	size_t size, buffer's capacity
   *
   *  @return	size_t byte quantity written
   *
   *  Reads data from secure channel
   *
   */
  size_t Write( const void *, size_t );

  /**
   *  Read
   *     use SSL_read to read data from an encrypted channel
   *
   *  @param	void * buffer to store data read
   *  @param	size_t size, buffer's capacity
   *
   *  @return	size_t byte quantity read
   *
   *  Reads data from secure channel
   *
   */
  size_t Read( void *, size_t );

  /**
   *   Show SSL certificates
   *
   */
  void ShowCerts();

  /**
   *   Return the name of the currently used cipher
   *
   */
  const char * GetCipher();
 
 private:
  /**
   *  SSLInit
   *     use SSL_new with a defined context
   *
   *  Create a SSL object
   *
   */
  void Init( bool = false );

  /**
   *  InitContext
   *     use SSL_library_init, OpenSSL_add_all_algorithms, SSL_load_error_strings, TLS_server_method, SSL_CTX_new
   *
   *  Creates a new SSL server context to start encrypted comunications, this context is stored in class instance
   *
   */
  void InitContext( bool );

  /**
   *  Load certificates
   *    verify and load certificates
   *
   *  @param	const char * certFileName, file containing certificate
   *  @param	const char * keyFileName, file containing keys
   *
   */
  void LoadCertificates( const char *, const char * );
 
  // Instance variables      
  void * SSLContext;				// SSL context
  void * SSLStruct;					// SSL BIO (Basic Input/Output)
 
 };
 
 #endif
 