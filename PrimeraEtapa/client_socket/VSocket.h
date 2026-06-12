/**
 *  Universidad de Costa Rica
 *  ECCI
 *  CI0123 Proyecto integrador de redes y sistemas operativos
 *  2025-i
 *  Grupos: 1 y 3
 *
 ****** VSocket base class interface
 *
 * (Fedora version)
 *
 */

#ifndef VSocket_h
#define VSocket_h
 
class VSocket {
 public:
 /**
   *  Class creator (constructor)
   *     use Unix socket system call
   *
   *  @param     char t: socket type to define
   *     's' for stream
   *     'd' for datagram
   *  @param     bool ipv6: if we need a IPv6 socket
   *
   */
  void BuildSocket( char, bool = false );

  /**
   * Class destructor
   *
   */
  ~VSocket();

  /**
   * Close method
   *    use Unix close system call (once opened a socket is managed like a file in Unix)
   *
   */
  void Close();

  /**
   * EstablishConnection method
   *   use "connect" Unix system call
   *
   * @param      char * host: host address in dot notation, example "10.84.166.62"
   * @param      int port: process address, example 80
   *
   */
  int EstablishConnection( const char *, int );

  /**
   * EstablishConnection method
   *   use "connect" Unix system call
   *
   * @param      char * host: host address in dns notation, example "os.ecci.ucr.ac.cr"
   * @param      char * service: process address, example "http"
   *
   */
  int EstablishConnection( const char *, const char * );
  virtual int MakeConnection( const char *, int ) = 0;
  virtual int MakeConnection( const char *, const char * ) = 0;

  virtual size_t Read( void *, size_t ) = 0;
  virtual size_t Write( const void *, size_t ) = 0;
  virtual size_t Write( const char * ) = 0;

  /**
   * Bind method
   *    use "bind" Unix system call (man 3 bind) (server mode)
   *
   * @param      int port: bind a unamed socket to a port defined in sockaddr structure
   *
   *  Links the calling process to a service at port
   *
   */
  int Bind( int );

  // UDP methods
  /**
   *  sendTo method
   *
   *  @param	const void * buffer: data to send
   *  @param	size_t size data size to send
   *  @param	void * addr address to send data
   *
   *  Send data to another network point (addr) without connection (Datagram)
   *
   */
  size_t sendTo( const void *, size_t, void * );

  /**
   *  recvFrom method
   *
   *  @param	const void * buffer: data to send
   *  @param	size_t size data size to send
   *  @param	void * addr address to receive from data
   *
   *  @return	size_t bytes received
   *
   *  Receive data from another network point (addr) without connection (Datagram)
   *
   */
  size_t recvFrom( void *, size_t, void * );

 protected:
  int idSocket;   // Socket identifier
  bool IPv6;      // Is IPv6 socket?
  int port;       // Socket associated port
  char type;      // Socket type (datagram, stream, etc.)
        
};

#endif // VSocket_h
