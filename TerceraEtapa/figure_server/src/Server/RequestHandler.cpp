#include "RequestHandler.hpp"
#include <sstream>
#include <string>
#include <iostream>
#include <unistd.h>
#include <cstring>
#include <sys/socket.h>

#define BUFSIZE 4096

void RequestHandler::handle(int client, FileSystemHandler* handler) {
  char buffer[BUFSIZE] = {0};
  int bytes;
  bool keepAlive = false;

  Socket *clientSocket = new Socket(client);

  while (true) {
    memset(buffer, 0, BUFSIZE);
    bytes = clientSocket->Read(buffer, BUFSIZE - 1);

    if (bytes <= 0) {
      if (bytes == 0) {
        break;
      }
      printf("BEGIN/ERROR/200/Solicitud inválida de cliente/END\n");
      continue;
    }

    buffer[bytes] = '\0';
    std::string request(buffer);

    if (request.find("Connection: keep-alive") != std::string::npos) {
      keepAlive = true;
    } else if (request.find("Connection: close") != std::string::npos) {
      keepAlive = false;
    }

    if (request.rfind("BEGIN/", 0) == 0) {
      std::cout << "Client Requested: " << request << std::endl;
      handleProtocol(clientSocket, handler, request);
      keepAlive = true;
    } else if (request.rfind("GET ", 0) == 0 || request.rfind("POST ", 0) == 0) {
      handleHTTP(clientSocket, handler, request, keepAlive);
    } else if (strcmp(buffer, "SALIR\n") == 0) {
      std::cout << "Client Requested: " << request << std::endl;
      break;
    } else {
      printf("BEGIN/ERROR/200/Solicitud inválida de cliente/END\n");
      snprintf(buffer, BUFSIZE, "Comando no reconocido: %s", request.c_str());
      clientSocket->Write(buffer, strlen(buffer));
      keepAlive = true;
    }

    if (!keepAlive) {
      break;
    }
  }
  clientSocket->Close();
}

void RequestHandler::handleProtocol(Socket *client, FileSystemHandler* handler, std::string request) {
  // Clean the \n that comes at the end of the request
  while (!request.empty() && (request.back() == '\n' || request.back() == '\r' || request.back() == ' ')) {
    request.pop_back();
  }

  char buffer[BUFSIZE] = {0};
  std::string command;

  const std::string prefix = "BEGIN/";
  const std::string suffix = "/END";
  
  if (request.rfind(prefix, 0) != 0 || request.size() < prefix.size() + suffix.size() ||
      request.substr(request.size() - suffix.size()) != suffix) {
    std::string errorMsg = "BEGIN/ERROR/200/Solicitud inválida de cliente/END\n";
    client->Write(errorMsg.c_str(), errorMsg.length());
    return;
  }

  command = request.substr(prefix.size(), request.size() - prefix.size() - suffix.size());

  if (command == "OBJECTS") {
    memset(buffer, 0, BUFSIZE);
    handler->printAvailableFiles(buffer);
    std::string response(buffer);
    if (response.back() != '\n') response += '\n';
    client->Write(response.c_str(), response.length());
  } else if (command.rfind("GET/", 0) == 0) {
    std::string fileName = command.substr(4);
    memset(buffer, 0, BUFSIZE);
    bool foundFile = handler->findFile(fileName.c_str(), buffer);

    if (!foundFile) {
      std::string errorMsg = "BEGIN/ERROR/201/Dibujo no encontrado/END\n";
      client->Write(errorMsg.c_str(), errorMsg.length());
    } else {
      std::string response(buffer);
      if (response.back() != '\n') response += '\n';

      std::string formattedResponse = "BEGIN/OK/\n" + response + "END";

      client->Write(formattedResponse.c_str(), formattedResponse.length());
    }
  } else {
    std::string errorMsg = "BEGIN/ERROR/200/Solicitud inválida de cliente/END\n";
    client->Write(errorMsg.c_str(), errorMsg.length());
  }
}

bool RequestHandler::isBrowserRequest(const std::string& request) {
  return request.find("User-Agent: Mozilla") != std::string::npos ||
          request.find("User-Agent: Chrome") != std::string::npos ||
          request.find("User-Agent: Safari") != std::string::npos ||
          request.find("User-Agent: Edge") != std::string::npos;
}


void RequestHandler::handleHTTP(Socket *client, FileSystemHandler* handler, std::string request, bool keepAlive) {
  bool isBrowser = isBrowserRequest(request);
  std::string response;
  std::string connectionHeader = keepAlive ? 
      "Connection: keep-alive\r\nKeep-Alive: timeout=30, max=100\r\n" : 
      "Connection: close\r\n";

  if (request.find("GET / ") == 0) {
    if (isBrowser) {
      std::string htmlContent = "<html><head><style>"
                              "body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }"
                              "h1 { color: #333; }"
                              "a { color: #3498db; text-decoration: none; font-size: 18px; }"
                              "a:hover { text-decoration: underline; }"
                              "</style></head><body>"
                              "<h1>File System</h1>"
                              "<p><a href='/Disk-01/'>Disk-01</a></p></body></html>";
      
      response = "HTTP/1.1 200 OK\r\n" + 
                connectionHeader + 
                "Content-Type: text/html\r\n" +
                "Content-Length: " + std::to_string(htmlContent.length()) + "\r\n\r\n" +
                htmlContent;
    } else {
      response = "Available: /Disk-01/\n";
    }
  } else if (request.find("GET /Disk-01/") == 0 && request.find(".txt") == std::string::npos) {
    char drawingList[BUFSIZE] = {0};
    handler->printAvailableFiles(drawingList);
    std::stringstream ss(drawingList);
    std::string line;
    
    if (isBrowser) {
      std::stringstream html;
      html << "<html><head><style>"
          << "body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }"
          << "h1 { color: #333; }"
          << "a { color: #3498db; text-decoration: none; font-size: 18px; }"
          << "a:hover { text-decoration: underline; }"
          << "div.file-list { margin-top: 20px; }"
          << "div.file-list a { display: block; margin-bottom: 10px; padding: 8px; border-radius: 5px; background-color: #e0e0e0; }"
          << "div.file-list a:hover { background-color: #3498db; color: white; }"
          << "</style></head><body><h1>Available Files</h1>";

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
          html << "<a href='/Disk-01/" << fileOnly << "'>" << fileOnly << "</a><br>";
        }
      }

      html << "</div></body></html>";
      
      std::string htmlContent = html.str();
      response = "HTTP/1.1 200 OK\r\n" + 
                connectionHeader + 
                "Content-Type: text/html\r\n" +
                "Content-Length: " + std::to_string(htmlContent.length()) + "\r\n\r\n" +
                htmlContent;
    } else {
      std::stringstream plain;
      while (std::getline(ss, line)) {
          size_t endPos = line.find("/END");
          if (endPos != std::string::npos) line = line.substr(0, endPos);
          size_t beginPos = line.find("BEGIN/OK/");
          if (beginPos != std::string::npos) line = line.substr(beginPos + 9);
          size_t lastSlash = line.find_last_of('/');
          std::string fileOnly = (lastSlash != std::string::npos) ? line.substr(lastSlash + 1) : line;
          if (!fileOnly.empty()) {
              plain << fileOnly << "\n";
          }
      }
      std::string textContent = plain.str();
      response = plain.str();
    }
  } else if (request.find("GET /Disk-01/") == 0 && request.find(".txt") != std::string::npos) {
    size_t start = request.find("GET /") + 5;
    size_t end = request.find(" ", start);
    std::string filename = request.substr(start, end - start);

    char drawing[BUFSIZE * 10] = {0};
    bool foundFile = handler->findFile(filename.c_str(), drawing);
    
    if (foundFile) {
      if (isBrowser) {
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
        std::string textContent(drawing);
        response = textContent;
      }
    } else {
      if (isBrowser) {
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
      } else {
        response = "Error 404: Drawing not found\n";
      }
    }
  } else {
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
  
  client->sendTo(response.c_str(), response.size(), 0);
}