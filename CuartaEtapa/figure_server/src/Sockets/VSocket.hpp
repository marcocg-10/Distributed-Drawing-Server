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
 **/

 #ifndef VSocket_h
 #define VSocket_h
 
 #include <cstdlib>
 
 /**
  * @class VSocket
  * @brief Base class for socket operations.
  * 
  * This class provides a generic interface for handling socket operations,
  * including establishing connections, reading and writing data, and 
  * managing socket states. It supports both stream and datagram sockets,
  * with abstract methods for connection management and data transfer.
  */
 class VSocket {
  public:
    
    /**
    * @brief Build and initialize a socket.
    * 
    * @param type The type of the socket (e.g., stream, datagram).
    * @param ipv6 Flag indicating whether to use IPv6 (default is false).
    */
    void BuildSocket( char type, bool ipv6 = false );
    
    /**
    * @brief Build and initialize a socket with a specified port.
    * 
    * @param port The port number to bind the socket to.
    */
    void BuildSocket( int port );
    
    /**
    * @brief Destructor for the VSocket class.
    * 
    * Cleans up the socket resources.
    */
    ~VSocket();
    
    /**
    * @brief Close the socket.
    * 
    * Closes the active socket connection.
    */
    void Close();
    
    /**
    * @brief Establish a connection to a remote server by IP address and port.
    * 
    * @param ip The IP address of the remote server.
    * @param port The port number to connect to.
    * @return A status code indicating success or failure.
    */
    int EstablishConnection( const char *ip, int port );
    
    /**
    * @brief Establish a connection to a remote server by hostname and port.
    * 
    * @param hostname The hostname of the remote server.
    * @param port The port number to connect to.
    * @return A status code indicating success or failure.
    */
    int EstablishConnection( const char *hostname, const char *port );
    
    /**
    * @brief Abstract method for making a connection (to be implemented by derived classes).
    * 
    * @param ip The IP address of the remote server.
    * @param port The port number to connect to.
    * @return A status code indicating success or failure.
    */
    virtual int MakeConnection( const char *ip, int port ) = 0;
    
    /**
    * @brief Abstract method for making a connection (to be implemented by derived classes).
    * 
    * @param hostname The hostname of the remote server.
    * @param port The port number to connect to.
    * @return A status code indicating success or failure.
    */
    virtual int MakeConnection( const char *hostname, const char *port ) = 0;
    
    /**
    * @brief Read data from the socket.
    * 
    * @param buffer A pointer to the buffer to store the read data.
    * @param size The size of the buffer.
    * @return The number of bytes successfully read.
    */
    virtual size_t Read( void *buffer, size_t size ) = 0;
    
    /**
    * @brief Write data to the socket.
    * 
    * @param buffer A pointer to the buffer containing data to write.
    * @param size The size of the buffer.
    * @return The number of bytes successfully written.
    */
    virtual size_t Write( const void *buffer, size_t size ) = 0;
    
    /**
    * @brief Write a string to the socket.
    * 
    * @param data A pointer to the null-terminated string.
    * @return The number of bytes successfully written.
    */
    virtual size_t Write( const char *data ) = 0;

    /**
    * @brief Bind a socket to a given address.
    * 
    * @param address The socket address.
    * @return A status code indicating success or failure.
    */
    int Bind( int address );
    
    /**
    * @brief Mark the socket as passive.
    * 
    * @param address The address to bind the socket to.
    * @return A status code indicating success or failure.
    */
    int MarkPassive( int address );
    
    /**
    * @brief Wait for a connection on the socket.
    * 
    * @return A status code indicating success or failure.
    */
    int WaitForConnection( void );
    
    /**
    * @brief Abstract method for accepting an incoming connection.
    * 
    * @return A pointer to a new VSocket object representing the accepted connection.
    */
    virtual VSocket * AcceptConnection() = 0;
    
    /**
    * @brief Shutdown part of a full-duplex connection.
    * 
    * @param how Specifies which side to shut down (e.g., read, write).
    * @return A status code indicating success or failure.
    */
    int Shutdown( int how );

    // UDP Methods
    
    /**
    * @brief Send data to a specified address using UDP.
    * 
    * @param buffer A pointer to the data to send.
    * @param size The size of the data.
    * @param address The address of the recipient.
    * @return The number of bytes successfully sent.
    */
    size_t sendTo( const void *buffer, size_t size, void *address );
    
    /**
    * @brief Receive data from a specified address using UDP.
    * 
    * @param buffer A pointer to the buffer to store received data.
    * @param size The size of the buffer.
    * @param address The address of the sender.
    * @return The number of bytes successfully received.
    */
    size_t recvFrom( void *buffer, size_t size, void *address );

    int getSocketId() {
      return this->idSocket;
    }

  protected:
    int idSocket;   ///< Socket identifier.
    bool IPv6;      ///< Flag indicating whether the socket uses IPv6.
    int port;       ///< Port associated with the socket.
    char type;      ///< Type of socket (e.g., datagram, stream).
 };
 
 #endif // VSocket_h