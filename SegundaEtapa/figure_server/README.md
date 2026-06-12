# Drawing Server and Secure Communication System

## Overview

This project implements a distributed system that provides secure communication between multiple components, including servers and clients, through TCP/SSL sockets and UDP-based discovery mechanisms.

The system combines several networking and systems concepts, including:

* Client-server communication
* SSL/TLS sockets
* Custom messaging protocol
* Multi-connection management
* Simulated network topologies
* Distributed file storage

## Building the Project

### Using the Makefile (Recommended)

The project can be compiled using the provided `Makefile`.

Navigate to:

```text
SecondStage/figure_server
```

and run:

```bash
make
```

This command compiles all required components automatically.

### Manual Compilation (g++)

The project can also be compiled manually using `g++`.

Before compiling, ensure that the OpenSSL development libraries are installed:

* Ubuntu/Debian:

```bash
sudo apt install libssl-dev
```

* Fedora:

```bash
sudo dnf install openssl-devel
```

Compile the project step by step using the following commands:

```bash
# Socket implementations
g++ -Wall -pthread -c src/Sockets/SSLSocket.cpp -o src/Sockets/SSLSocket.o
g++ -Wall -pthread -c src/Sockets/Socket.cpp -o src/Sockets/Socket.o
g++ -Wall -pthread -c src/Sockets/VSocket.cpp -o src/Sockets/VSocket.o

# File system implementation
g++ -Wall -pthread -c src/FileSystem/FileSystemHandler.cpp -o src/FileSystem/FileSystemHandler.o
g++ -Wall -pthread -c src/FileSystem/Data.cpp -o src/FileSystem/Data.o

# Server executable
g++ -o Server src/Server.cpp \
  src/Sockets/SSLSocket.o src/Sockets/Socket.o src/Sockets/VSocket.o \
  src/FileSystem/FileSystemHandler.o src/FileSystem/Data.o \
  -lssl -lcrypto

# Client executable
g++ -o Client src/Client.cpp \
  src/Sockets/SSLSocket.o src/Sockets/Socket.o src/Sockets/VSocket.o \
  src/FileSystem/FileSystemHandler.o src/FileSystem/Data.o \
  -lssl -lc
```

## Running the System

To test the system, two terminal windows are required.

### Start the Server

In the first terminal, launch the server:

```bash
./Server
```

Optionally, a custom port may be specified:

```bash
./Server <port>
```

If no port is provided, the server listens on port:

```text
4321
```

### Start the Client

In a second terminal, launch the client:

```bash
./Client <hostname> <port>
```

Both arguments are required.

Example:

```bash
./Client localhost 4321 < tests/test003.txt
```

This command connects the client to a server running locally on port `4321` and executes the test scenario contained in:

```text
tests/test003.txt
```

## System Components

### Server

The server manages:

* Client connections
* Secure communication channels
* Request processing
* Figure storage and retrieval
* File system interactions

### Client

The client is responsible for:

* Connecting to the server
* Sending requests using the project's custom protocol
* Receiving and displaying server responses

### File System

The custom file system provides:

* Persistent figure storage
* Object retrieval
* Data organization
* Storage management

### Secure Communication Layer

The networking layer supports:

* TCP communication
* SSL/TLS encryption
* UDP discovery mechanisms

This allows secure communication between system components while supporting dynamic discovery within the network.

## Technologies Used

* C++
* TCP Sockets
* UDP Sockets
* OpenSSL
* SSL/TLS
* GNU Make
* Linux
