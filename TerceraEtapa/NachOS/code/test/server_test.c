#include "syscall.h"

int main() {
   int id;
   char a[ 512 ];
   int bytesRead;

   id = Socket( AF_INET_NachOS, SOCK_STREAM_NachOS );

   // Ejemlo de Connect que venia en el socket original
   // Connect( id, "163.178.104.187", 80 );
   // Write( "GET / HTTP/1.0\r\n\r\n", 32, id );
   
   // Ejemplo de Connect con servidor similar al dado profesor (Propia IP)
   // Connect( id, "192.168.100.34", 80 );
   // Write( "GET / HTTP/1.0\r\n\r\n", 32, id );
   
   // Ejemplo con el servidor de dibujos del profesor
   Connect( id, "192.168.100.34", 8080 );
   Write("GET /Disk-01/sonic.txt HTTP/1.1\r\nHost: localhost\r\n\r\n", 58, id);

   // Ciclo para leer la figura completa
   while ((bytesRead = (Read(a, 512, id))) > 0) {
      Write(a, bytesRead, 1);
   }
   Close( id );

}