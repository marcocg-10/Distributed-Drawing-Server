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
 */
 
// SSL includes
#include <openssl/ssl.h>
#include <openssl/err.h>

#include <stdexcept>
#include <regex>

#include "SSLSocket.h"
#include "Socket.h"

SSLSocket::SSLSocket( bool IPv6 ) {

  this->BuildSocket( 's', IPv6 );

  this->SSLContext = nullptr;
  this->SSLStruct = nullptr;

  this->Init();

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
  this->InitContext(serverContext);

  SSL* ssl = SSL_new((SSL_CTX*) this->SSLContext);
  if (!ssl) {
      throw std::runtime_error("SSLSocket::Init: Failed to create SSL structure");
  }

  this->SSLStruct = (void*) ssl;

}

void SSLSocket::InitContext( bool serverContext ) {
  const SSL_METHOD* method;
    
  if (serverContext) {
    method = TLS_server_method();
  } else {
    method = TLS_client_method();
  }

  SSL_CTX* context = SSL_CTX_new(method);
  if (!context) {
    throw std::runtime_error("SSLSocket::InitContext: Failed to create SSL context");
  }

  this->SSLContext = (void*) context;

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

  if (this->EstablishConnection(hostName, port) != EXIT_SUCCESS) {
    return EXIT_FAILURE;
  }

  // Now set the file descriptor for SSL
  if (SSL_set_fd((SSL*)this->SSLStruct, this->idSocket) == 0) {
    throw std::runtime_error("SSLSocket::Connect: Failed to associate socket with SSL");
  }

  // Perform SSL handshake
  if (SSL_connect((SSL*)this->SSLStruct) <= 0) {
    throw std::runtime_error("SSLSocket::Connect: SSL connection failed");
  }

  return EXIT_SUCCESS;
}

int SSLSocket::MakeConnection( const char * host, const char * service ) {

  // First establish a normal TCP connection using the service name
  if (this->MakeConnection(host, service) != EXIT_SUCCESS) {
    return EXIT_FAILURE;
  }

  // Now set the file descriptor for SSL
  if (SSL_set_fd((SSL*)this->SSLStruct, this->idSocket) == 0) {
    throw std::runtime_error("SSLSocket::Connect: Failed to associate socket with SSL");
  }

  // Perform SSL handshake
  if (SSL_connect((SSL*)this->SSLStruct) <= 0) {
    throw std::runtime_error("SSLSocket::Connect: SSL connection failed");
  }

  return EXIT_SUCCESS;
}

size_t SSLSocket::Read(void *buffer, size_t size) {
  int bytesRead = SSL_read((SSL*)this->SSLStruct, buffer, size);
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

size_t SSLSocket::Write( const char * string ) {
  SSL *ssl = reinterpret_cast<SSL *>(this->SSLStruct);

  int bytesWritten = SSL_write(ssl, string, strlen(string));

  if (bytesWritten < 0) {
    throw std::runtime_error("SSLSocket::Write: SSL write failed");
  }
  return bytesWritten;
}

size_t SSLSocket::Write( const void * buffer, size_t size ) {
  int bytesWritten = SSL_write((SSL*)this->SSLStruct, buffer, size);
  if (bytesWritten < 0) {
    throw std::runtime_error("SSLSocket::Write: SSL write failed");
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

/**
 *   Return the name of the currently used cipher
 *
 */
const char * SSLSocket::GetCipher() {

  return SSL_get_cipher( reinterpret_cast<SSL *>( this->SSLStruct ) );

}
