#include <sys/socket.h>
#include <unistd.h>

#include <sstream>
#include <string>
#include <iostream>
#include <cstring>

#include "RequestHandler.hpp"
#include "Socket.hpp"

#define BUFSIZE 4096  // Buffer size for reading client requests

void RequestHandler::handle(int client, FileSystemHandler* handler) {
  char buffer[BUFSIZE] = {0};  // Initialize buffer with zeros
  int bytes;                   // Stores number of bytes read
  bool keepAlive = false;      // Connection persistence flag

  // Create socket wrapper for the client connection
  Socket *clientSocket = new Socket(client);

  // Main request handling loop
  while (true) {
    memset(buffer, 0, BUFSIZE);  // Clear buffer before each read
    bytes = clientSocket->Read(buffer, BUFSIZE - 1);  // Read client request

    // Handle read errors or connection closure
    if (bytes <= 0) {
      if (bytes == 0) {
        break;  // Client closed connection
      }
      printf("BEGIN/ERROR/200/Solicitud inválida de cliente/END\n");
      continue;
    }

    // Null-terminate the received data and convert to string
    buffer[bytes] = '\0';
    std::string request(buffer);

    std::cout << "[REQUEST] " << request << std::endl;  // Log the request

    // Check for keep-alive headers
    if (request.find("Connection: keep-alive") != std::string::npos) {
      keepAlive = true;
    } else if (request.find("Connection: close") != std::string::npos) {
      keepAlive = false;
    }
    
    // Route the request based on protocol
    if (request.rfind("BEGIN/", 0) == 0) {
      handleProtocol(clientSocket, handler, request);  // Handle custom protocol
      keepAlive = true;
    } else if (request.rfind("GET ", 0) == 0 || request.rfind("POST ", 0) == 0) {
      handleHTTP(clientSocket, handler, request, keepAlive);  // Handle HTTP
    } else if (strcmp(buffer, "SALIR\n") == 0) {
      break;  // Exit command
    } else {
      printf("BEGIN/ERROR/200/Solicitud inválida de cliente/END\n");
      snprintf(buffer, BUFSIZE, "Comando no reconocido: %s", request.c_str());
      clientSocket->Write(buffer, strlen(buffer));  // Send error response
      keepAlive = true;
    }

    // Close connection if not keep-alive
    if (!keepAlive) {
      break;
    }
  }
  clientSocket->Close();  // Close client connection
}

void RequestHandler::handleProtocol(Socket *client, FileSystemHandler* handler, std::string request) {
  // Clean trailing whitespace and newlines from request
  while (!request.empty() && (request.back() == '\n' || request.back() == '\r' || request.back() == ' ')) {
    request.pop_back();
  }

  char buffer[BUFSIZE] = {0};  // Initialize response buffer
  std::string command;         // Stores extracted command

  // Protocol format constants
  const std::string prefix = "BEGIN/";
  const std::string suffix = "/END";
  
  // Validate protocol format
  if (request.rfind(prefix, 0) != 0 || request.size() < prefix.size() + suffix.size() ||
      request.substr(request.size() - suffix.size()) != suffix) {
    std::string errorMsg = "BEGIN/ERROR/200/Solicitud inválida de cliente/END\n";
    client->Write(errorMsg.c_str(), errorMsg.length());
    return;
  }

  // Extract command between prefix and suffix
  command = request.substr(prefix.size(), request.size() - prefix.size() - suffix.size());

  // Handle OBJECTS command - list available files
  if (command == "OBJECTS") {
    memset(buffer, 0, BUFSIZE);
    handler->printAvailableFiles(buffer);  // Get file list from filesystem
    std::string response(buffer);
    if (response.back() != '\n') response += '\n';  // Ensure newline
    client->Write(response.c_str(), response.length());
  } 
  // Handle GET command - retrieve specific file
  else if (command.rfind("GET/", 0) == 0) {
    std::string fileName = command.substr(4);  // Extract filename
    memset(buffer, 0, BUFSIZE);
    bool foundFile = handler->findFile(fileName.c_str(), buffer);

    if (!foundFile) {
      std::string errorMsg = "BEGIN/ERROR/201/Dibujo no encontrado/END\n";
      client->Write(errorMsg.c_str(), errorMsg.length());
    } else {
      std::string response(buffer);
      if (response.back() != '\n') response += '\n';

      // Format successful response
      std::string formattedResponse = "BEGIN/OK/\n" + response + "END";
      client->Write(formattedResponse.c_str(), formattedResponse.length());
    }
  } else {
    // Handle unknown commands
    std::string errorMsg = "BEGIN/ERROR/200/Solicitud inválida de cliente/END\n";
    client->Write(errorMsg.c_str(), errorMsg.length());
  }
}

void RequestHandler::handleHTTP(Socket *client, FileSystemHandler* handler, std::string request, bool keepAlive) {
  std::string response;
  // Set connection headers based on keep-alive setting
  std::string connectionHeader = keepAlive ? 
      "Connection: keep-alive\r\nKeep-Alive: timeout=30, max=100\r\n" : 
      "Connection: close\r\n";

  // Handle root URL request
  if (request.find("GET / ") == 0) {
    // Create simple HTML page with link to Disk-01
    std::string htmlContent = "<html><head><style>"
                              "body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }"
                              "h1 { color: #333; }"
                              "a { color: #3498db; text-decoration: none; font-size: 18px; }"
                              "a:hover { text-decoration: underline; }"
                              "</style></head><body>"
                              "<h1>File System</h1>"
                              "<p><a href='/Disk-01/'>Disk-01</a></p></body></html>";

    // Build full HTTP response
    response = "HTTP/1.1 200 OK\r\n" + 
               connectionHeader + 
               "Content-Type: text/html\r\n" +
               "Content-Length: " + std::to_string(htmlContent.length()) + "\r\n\r\n" +
               htmlContent;

  // Handle request for Disk-01 directory listing
  } else if (request.find("GET /Disk-01/") == 0 && request.find(".txt") == std::string::npos) {
    char drawingList[BUFSIZE] = {0};
    handler->printAvailableFiles(drawingList);  // Get file list
    std::stringstream ss(drawingList);
    std::string line;

    // Build HTML page with styled file list
    std::stringstream html;
    html << "<html><head><style>"
         << "body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }"
         << "h1 { color: #333; }"
         << "a { color: #3498db; text-decoration: none; font-size: 18px; }"
         << "a:hover { text-decoration: underline; }"
         << "div.file-list { margin-top: 20px; }"
         << "div.file-list a { display: block; margin-bottom: 10px; padding: 8px; border-radius: 5px; background-color: #e0e0e0; }"
         << "div.file-list a:hover { background-color: #3498db; color: white; }"
         << "</style></head><body><h1>Available Files</h1><div class='file-list'>";

    // Process each file and create links
    while (std::getline(ss, line)) {
      size_t endPos = line.find("/END");
      if (endPos != std::string::npos) line = line.substr(0, endPos);
      size_t beginPos = line.find("BEGIN/OK/");
      if (beginPos != std::string::npos) line = line.substr(beginPos + 9);
      size_t lastSlash = line.find_last_of('/');
      std::string fileOnly = (lastSlash != std::string::npos) ? line.substr(lastSlash + 1) : line;
      if (!fileOnly.empty()) {
        html << "<a href='/Disk-01/" << fileOnly << "'>" << fileOnly << "</a>";
      }
    }

    html << "</div></body></html>";
    std::string htmlContent = html.str();

    response = "HTTP/1.1 200 OK\r\n" + 
               connectionHeader + 
               "Content-Type: text/html\r\n" +
               "Content-Length: " + std::to_string(htmlContent.length()) + "\r\n\r\n" +
               htmlContent;

  // Handle request for specific text file
  } else if (request.find("GET /Disk-01/") == 0 && request.find(".txt") != std::string::npos) {
    size_t start = request.find("GET /") + 5;
    size_t end = request.find(" ", start);
    std::string filename = request.substr(start, end - start);  // Extract filename

    char drawing[BUFSIZE * 10] = {0};  // Larger buffer for file content
    bool foundFile = handler->findFile(filename.c_str(), drawing);

    if (foundFile) {
      // Create HTML page displaying file content with monospace font
      std::string htmlContent = "<html><head><style>"
                                "body { font-family: Courier, monospace; background-color: #ffffff; "
                                "margin: 40px; color: #333; }"
                                "pre { background-color: #f4f4f4; padding: 20px; "
                                "border-radius: 5px; font-size: 14px; "
                                "white-space: pre-wrap; word-wrap: break-word; }"
                                "h1 { color: #333; }"
                                "</style></head><body><h1>Drawing: " + 
                                filename + "</h1><pre>" + drawing + "</pre></body></html>";

      response = "HTTP/1.1 200 OK\r\n" + 
                 connectionHeader + 
                 "Content-Type: text/html\r\n" +
                 "Content-Length: " + std::to_string(htmlContent.length()) + "\r\n\r\n" +
                 htmlContent;
    } else {
      // File not found - error page
      std::string htmlContent = "<html><head><style>"
                                "body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }"
                                "h1 { color: #c0392b; }"
                                "a { color: #3498db; text-decoration: none; font-size: 18px; }"
                                "a:hover { text-decoration: underline; }"
                                "</style></head><body>"
                                "<h1>201 - Drawing not found</h1>"
                                "<p>The file or resource you requested was not found on this server.</p>"
                                "<p><a href='/Disk-01/'>Go to Disk-01</a></p>"
                                "</body></html>";

      response = "HTTP/1.1 201 Drawing not found\r\n" + 
                 connectionHeader + 
                 "Content-Type: text/html\r\n" +
                 "Content-Length: " + std::to_string(htmlContent.length()) + "\r\n\r\n" +
                 htmlContent;
    }

  } else {
    // Default response for unrecognized paths
    std::string htmlContent = "<html><head><style>"
                              "body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }"
                              "h1 { color: #c0392b; }"
                              "a { color: #3498db; text-decoration: none; font-size: 18px; }"
                              "a:hover { text-decoration: underline; }"
                              "</style></head><body>"
                              "<h1>200 - Invalid Request</h1>"
                              "<p>The file or resource you requested was not found on this server.</p>"
                              "<p><a href='/Disk-01/'>Go to Disk-01</a></p>"
                              "</body></html>";

    response = "HTTP/1.1 200 Invalid Request\r\n" + 
               connectionHeader + 
               "Content-Type: text/html\r\n" +
               "Content-Length: " + std::to_string(htmlContent.length()) + "\r\n\r\n" +
               htmlContent;
  }

  // Send the complete HTTP response to client
  client->sendTo(response.c_str(), response.size(), 0);
}