/**
  *  Universidad de Costa Rica
  *  ECCI
  *  CI0123 Proyecto integrador de redes y sistemas operativos
  *  2025-i
  *  Grupos: 1 y 3
  *
  *   Socket client/server example with threads
  *
  * (Fedora version)
  *
 **/
 
#include <iostream>
#include <thread>
#include <netinet/in.h>
#include <unistd.h>
#include <sstream>
#include <fstream>

#include "Sockets/SSLSocket.hpp"
#include "FileSystem/FileSystemHandler.hpp"

#define PORT 4321
#define HTTP_PORT 8080
#define BUFSIZE 4096

void task(SSLSocket * client, FileSystemHandler* handler) {
  char buffer[BUFSIZE] = {0};
  int bytes;

  client->ShowCerts();

  while (true) {
    memset(buffer, 0, BUFSIZE);
    bytes = client->Read(buffer, BUFSIZE - 1);

    if (bytes <= 0) {
      printf("BEGIN/ERROR/200/Solicitud inválida de cliente/END");
      continue;
    }

    if(strcmp(buffer, "SALIR") == 0) {
      printf("Cliente se desconectó.\n");
      break;
    }

    buffer[bytes] = '\0';
    printf("Client requested: \"%s\"\n", buffer);

    std::string msg(buffer);
    std::string command;

    const std::string prefix = "BEGIN/";
    const std::string suffix = "/END";

    if (msg.rfind(prefix, 0) == 0 && msg.size() >= prefix.size() + suffix.size() &&
        msg.substr(msg.size() - suffix.size()) == suffix) {
      command = msg.substr(prefix.size(), msg.size() - prefix.size() - suffix.size());
    } else {
      command = msg;
      printf("BEGIN/ERROR/200/Solicitud inválida de cliente/END\n");
      snprintf(buffer, BUFSIZE, "Comando no reconocido: %s", msg.c_str());
      client->Write(buffer, BUFSIZE);
      continue;
    }

    if (command == "OBJECTS") {
      memset(buffer, 0, BUFSIZE);
      handler->printAvailableFiles(buffer);
      client->Write(buffer, BUFSIZE);
    } else if (command.rfind("GET/", 0) == 0) {
      std::string fileName = command.substr(4);
      memset(buffer, 0, BUFSIZE);
      handler->findFile(fileName.c_str(), buffer);
    
      if (strlen(buffer) == 0) {
        printf("BEGIN/ERROR/201/Dibujo no encontrado/END\n");
        snprintf(buffer, BUFSIZE, "No se encontró el dibujo que solicitó.");
      }
    
      client->Write(buffer, BUFSIZE);
    } else {
      printf("BEGIN/ERROR/200/Solicitud inválida de cliente/END\n");
      snprintf(buffer, BUFSIZE, "Comando no reconocido: %s", command.c_str());
      client->Write(buffer, BUFSIZE);
    }
  }
}

void startHTTPServer(FileSystemHandler* handler) {
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  sockaddr_in address{};
  int addrlen = sizeof(address);
  char buffer[BUFSIZE] = {0};

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(HTTP_PORT);

  bind(server_fd, (struct sockaddr*)&address, sizeof(address));
  listen(server_fd, 3);

  while (true) {
    int new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
    memset(buffer, 0, BUFSIZE);
    read(new_socket, buffer, BUFSIZE - 1);
    std::string request(buffer);
    std::string response;

    if (request.find("GET / ") == 0) {
      response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
                 "<html><head><style>"
                 "body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }"
                 "h1 { color: #333; }"
                 "a { color: #3498db; text-decoration: none; font-size: 18px; }"
                 "a:hover { text-decoration: underline; }"
                 "</style></head><body>"
                 "<h1>File System</h1>"
                 "<p><a href='/Disk-01/'>Disk-01</a></p></body></html>";
    } else if (request.find("GET /Disk-01/") == 0 && request.find(".txt") == std::string::npos) {
      std::stringstream html;
      char drawingList[BUFSIZE] = {0};
      handler->printAvailableFiles(drawingList);
    
      html << "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
           << "<html><head><style>"
           << "body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }"
           << "h1 { color: #333; }"
           << "a { color: #3498db; text-decoration: none; font-size: 18px; }"
           << "a:hover { text-decoration: underline; }"
           << "div.file-list { margin-top: 20px; }"
           << "div.file-list a { display: block; margin-bottom: 10px; padding: 8px; border-radius: 5px; background-color: #e0e0e0; }"
           << "div.file-list a:hover { background-color: #3498db; color: white; }"
           << "</style></head><body><h1>Available Files</h1>";

      std::stringstream ss(drawingList);
      std::string line;
      while (std::getline(ss, line)) {
        size_t endPos = line.find("/END");
        if (endPos != std::string::npos) {
          line = line.substr(0, endPos);
        }
    
        size_t beginPos = line.find("BEGIN/OK/");
        if (beginPos != std::string::npos) {
          line = line.substr(beginPos + 9);
        }
    
        size_t lastSlash = line.find_last_of('/');
        std::string fileOnly = (lastSlash != std::string::npos) ? line.substr(lastSlash + 1) : line;
    
        if (!fileOnly.empty()) {
          std::string encodedFileOnly = fileOnly;
          html << "<a href='/Disk-01/" << encodedFileOnly << "'>" << fileOnly << "</a><br>";
        }
      }
      html << "</div></body></html>";
      response = html.str();
    } else if (request.find("GET /Disk-01/") == 0 && request.find(".txt") != std::string::npos) {
      size_t start = request.find("GET /") + 5;
      size_t end = request.find(" ", start);
      std::string filename = request.substr(start, end - start); // e.g., Disk-01/shrek.txt
    
      char drawing[BUFSIZE * 10] = {0};
      handler->findFile(filename.c_str(), drawing);
    
      std::string html = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
                         "<html><head><style>"
                         "body { font-family: Courier, monospace; background-color: #ffffff; margin: 40px; color: #333; }"
                         "pre { background-color: #f4f4f4; padding: 20px; border-radius: 5px; font-size: 14px; white-space: pre-wrap; word-wrap: break-word; }"
                         "h1 { color: #333; }"
                         "</style></head><body><h1>Drawing: " + filename + "</h1><pre>";
      html += drawing;
      html += "</pre></body></html>";
    
      response = html;
    } else {
      response = "HTTP/1.1 404 Not Found\r\n\r\nNot Found";
    }

    send(new_socket, response.c_str(), response.size(), 0);
    close(new_socket);
  }
}

int main(int argc, char *argv[]) {
  SSLSocket * server, * client;  std::thread * worker;
  int port = PORT;
  
  if ( argc > 1 ) {
    port = atoi( argv[ 1 ] );
  }

  FileSystemHandler* handler = new FileSystemHandler();

  server = new SSLSocket();
  server->Bind( port );
  server->MarkPassive( 10 );
  server->InitServer( "src/ci0123.pem", "src/ci0123.key" );

  std::thread httpServerThread(startHTTPServer, handler);
  httpServerThread.detach();

  for( ; ; ) {
    client = server->Accept();
    worker = new std::thread( task, client, handler);	// service connection
  }
}
