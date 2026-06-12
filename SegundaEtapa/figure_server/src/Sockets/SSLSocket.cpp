

/**
  *  Universidad de Costa Rica
  *  ECCI
  *  CI0123 Proyecto integrador de redes y sistemas operativos
  *  2025-i
  *  Grupos: 1 y 3
  *
  *  Socket class implementation
  *
  * (Fedora version)
  *
 **/
 
// SSL includes
#include <openssl/ssl.h>
#include <openssl/err.h>

#include <stdexcept>

#include "SSLSocket.hpp"
#include "Socket.hpp"

SSLSocket::SSLSocket( bool IPv6 ) {

  this->BuildSocket( 's', IPv6 );

  this->SSLContext = nullptr;
  this->SSLStruct = nullptr;

  this->Init();					// Initializes to client context

}

SSLSocket::SSLSocket( char * certFileName, char * keyFileName, bool IPv6 ) {
  this->BuildSocket('s', IPv6);

  this->SSLContext = nullptr;
  this->SSLStruct = nullptr;

  this->Init(true);

  this->LoadCertificates(certFileName, keyFileName);
}

SSLSocket::SSLSocket( int id ) {

  this->BuildSocket('s');

  this->idSocket = id;

  this->SSLContext = nullptr;
  this->SSLStruct = nullptr;

  this->Init();

}

SSLSocket::~SSLSocket() {

// SSL destroy
  if ( nullptr != this->SSLContext ) {
    SSL_CTX_free( reinterpret_cast<SSL_CTX *>( this->SSLContext ) );
  }
  if ( nullptr != this->SSLStruct ) {
    SSL_free( reinterpret_cast<SSL *>( this->SSLStruct ) );
  }

  this->Close();
}

void SSLSocket::Init( bool serverContext ) {
  this->InitContext( serverContext );

  SSL * ssl  = SSL_new((SSL_CTX *)this->SSLContext);

  if (ssl == nullptr) {
    throw std::runtime_error( "SSLSocket::InitContext( bool )" );
  }

  this->SSLStruct = (void *) ssl;
}

void SSLSocket::InitContext( bool serverContext ) {
  const SSL_METHOD * method;

  SSL_library_init();
  SSL_load_error_strings();
  OpenSSL_add_all_algorithms();

  if ( serverContext ) {
    method = TLS_server_method();
  } else {
    method = TLS_client_method();
  }
  if ( nullptr == method ) {
    throw std::runtime_error( "SSLSocket::InitContext( bool )" );
  }

  SSL_CTX * context = SSL_CTX_new(method);
  if ( nullptr == context ) {
    throw std::runtime_error( "SSLSocket::InitContext( bool )" );
  }

  this->SSLContext = (void *) context;
}

void SSLSocket::LoadCertificates( const char * certFileName, const char * keyFileName ) {
  SSL_CTX* ctx = reinterpret_cast<SSL_CTX*>(this->SSLContext);

  if (SSL_CTX_use_certificate_file(ctx, certFileName, SSL_FILETYPE_PEM) <= 0) {
    throw std::runtime_error("SSLSocket::LoadCertificates: Failed to load certificate");
  }

  if (SSL_CTX_use_PrivateKey_file(ctx, keyFileName, SSL_FILETYPE_PEM) <= 0) {
    throw std::runtime_error("SSLSocket::LoadCertificates: Failed to load private key");
  }

  if (!SSL_CTX_check_private_key(ctx)) {
    throw std::runtime_error("SSLSocket::LoadCertificates: Private key does not match the certificate");
  }
}

int SSLSocket::MakeConnection( const char * hostName, int port ) {
  int st = this->EstablishConnection( hostName, port );		// Establish a non ssl connection first
  if (st == -1){
    throw std::runtime_error( "SSLSocket::MakeConnection(const char*, int)");
  }

  // Call SSL_set_fd
  int setFD = SSL_set_fd((SSL *)this->SSLStruct, this->idSocket);
  if (setFD == 0){
    throw std::runtime_error( "SSLSocket::MakeConnection(const char*, int)");
  }
  
  // Call SSL_connect()
  int sslConnect = SSL_connect((SSL *)this->SSLStruct);
  if (sslConnect <= 0){
    throw std::runtime_error( "SSLSocket::MakeConnection(const char*, int)");
  }

  return st;
}

int SSLSocket::MakeConnection( const char * host, const char * service ) {
  int st = this->EstablishConnection(host, service);		// Establish a non ssl connection first
  if (st == -1){
    throw std::runtime_error( "SSLSocket::MakeConnection(const char*, int)");
  }

  // Call SSL_set_fd
  int setFD = SSL_set_fd((SSL *)this->SSLStruct, this->idSocket);
  if (setFD == 0){
    throw std::runtime_error( "SSLSocket::MakeConnection(const char*, int)");
  }
  
  // Call SSL_connect()
  int sslConnect = SSL_connect((SSL *)this->SSLStruct);
  if (sslConnect <= 0){
    throw std::runtime_error( "SSLSocket::MakeConnection(const char*, int)");
  }

  return st;
}

size_t SSLSocket::Read( void * buffer, size_t size ) {
  size_t bytesRead = SSL_read((SSL *)this->SSLStruct, buffer, (int)size);;

  if ( bytesRead <= 0 ) {
    throw std::runtime_error( "SSLSocket::Read( void *, size_t )" );
  }

  return bytesRead;
}

size_t SSLSocket::Write( const char * string ) {
  size_t bytesWritten = SSL_write((SSL *)this->SSLStruct, (const void *) string,
      sizeof(string));

  if ( bytesWritten <= 0 ) {
    throw std::runtime_error( "SSLSocket::Write( const char *)" );
  }

  return bytesWritten;
}

size_t SSLSocket::Write( const void * buffer, size_t size ) {
  size_t bytesWritten = SSL_write((SSL *)this->SSLStruct, buffer, size);

  if ( bytesWritten <= 0 ) {
    throw std::runtime_error( "SSLSocket::Write( const char *)" );
  }

  return bytesWritten;
}

void SSLSocket::ShowCerts() {
  X509 *cert;
  char *line;

  cert = SSL_get_peer_certificate( (SSL *) this->SSLStruct );		 // Get certificates (if available)
  if ( nullptr != cert ) {
    printf("Server certificates:\n");
    line = X509_NAME_oneline( X509_get_subject_name( cert ), 0, 0 );
    printf( "Subject: %s\n", line );
    free( line );
    line = X509_NAME_oneline( X509_get_issuer_name( cert ), 0, 0 );
    printf( "Issuer: %s\n", line );
    free( line );
    X509_free( cert );
  } else {
    printf( "No certificates.\n" );
  }
}

const char * SSLSocket::GetCipher() {

  return SSL_get_cipher( reinterpret_cast<SSL *>( this->SSLStruct ) );

}

SSLSocket* SSLSocket::Accept() {
  VSocket* accepted = this->AcceptConnection();
  SSLSocket* clientSSL = dynamic_cast<SSLSocket*>(accepted);

  if (!clientSSL) {
    throw std::runtime_error("SSLSocket::Accept: Failed to cast accepted socket");
  }

  clientSSL->CopyContext(this);

  if (SSL_accept((SSL*)clientSSL->SSLStruct) <= 0) {
    throw std::runtime_error("SSLSocket::Accept: SSL accept failed");
  }

  return clientSSL;
}

VSocket* SSLSocket::AcceptConnection() {
  int id;
  VSocket * peer;

  id = this->WaitForConnection();

  peer = new SSLSocket( id );

  return peer;
}

void SSLSocket::CopyContext(SSLSocket* original) {
  this->SSLContext = original->SSLContext;
  SSL* ssl = SSL_new((SSL_CTX*) this->SSLContext);
  if (!ssl) {
      throw std::runtime_error("SSLSocket::CopyContext: Failed to create SSL structure");
  }
  this->SSLStruct = ssl;

  SSL_set_fd(ssl, this->idSocket);
}

void SSLSocket::InitServerContext() {
  this->InitContext(true);
}

void SSLSocket::InitServer(const char* certFileName, const char* keyFileName) {
  this->InitServerContext();
  this->LoadCertificates(certFileName, keyFileName);
}
