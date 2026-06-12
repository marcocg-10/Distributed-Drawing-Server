/**
 *
 *   UCR-ECCI
 *
 *   This tests IPv4 TCP client normal or SSL according to parameters extracting
 *   a valid drawing from a valid directory.
 *
 */

 #include <stdio.h>
 #include <string.h>
 
 #include "VSocket.h"
 #include "Socket.h"
 #include "SSLSocket.h"
 
 #define	MAXBUF	1024
 
int main( int argc, char * argv[] ) {
  VSocket * client;
  int st, port = 80;
  char a[ MAXBUF ];
  char * os = (char *) "163.178.104.62";
  char * osi = (char *) "os.ecci.ucr.ac.cr";
  
  char * lego = (char *) "GET /aArt/index.php?disk=Disk-01&fig=whale-1.txt\r\nHTTP/v1.1\r\nhost: redes.ecci\r\n\r\n";
  
  if (argc > 1 ) {
    port = 443;
    client = new SSLSocket();
  } else {
    client = new Socket( 's' );
    port = 80;
  }

  memset( a, 0 , MAXBUF );
  client->MakeConnection( os, port );
  client->Write(  (char * ) lego, strlen( lego ) );
  st = client->Read( a, MAXBUF );
  printf( "Bytes read %d\n%s\n", st, a);

}