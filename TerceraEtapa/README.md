# Distributed Drawing Platform

# Project Components

This stage integrates all major components developed throughout the project into a complete client-server platform capable of storing, serving, and managing drawing data through multiple communication interfaces.

The system combines a custom communication protocol, an extensible file system, a NachOS client, and network infrastructure simulation into a unified architecture.

## Figure Server

The `figure_server` directory contains the main server implementation responsible for storing and serving figures using the project's custom file system.

The server supports two communication mechanisms:

* HTTP requests
* Custom protocol requests

To support both interfaces, separate request handlers were implemented while sharing the same server process architecture.

Both communication methods are handled within the child processes created through the `fork()` system call.

### Key Features

* Figure storage and retrieval
* HTTP support
* Custom protocol support
* Multi-process architecture
* Integration with the custom file system

## NachOS Client

The client implementation can be found in:

```text
NachOS/code/test/client.c
```

The client continuously accepts requests until the user issues the command:

```text
EXIT
```

which gracefully closes the connection with the server.

The client supports both communication formats:

### Custom Protocol

```text
BEGIN
...
END
```

### HTTP Requests

```http
GET /resource HTTP/1.1
```

This allows interoperability between traditional web clients and applications that use the custom protocol.

## Communication Protocol

The `protocol` directory contains the complete specification of the communication protocol designed for the project.

The protocol defines:

* Message structure
* Request formats
* Response formats
* Communication workflow
* Error handling mechanisms

## Protocol Simulation

The `protocol_simulation` directory contains a representative implementation of the communication protocol.

The simulation models the different system agents using independent threads and synchronized message queues.

This environment was used to validate protocol behavior before integrating it into the complete system.

## Network Infrastructure

The `switches_config` directory contains the network infrastructure used during the project.

Included resources:

* Packet Tracer topology
* Layer 2 switch configuration
* Layer 3 switch configuration
* Six-island laboratory network design

These configurations represent the networking environment used to test communication between the different system components.

# User Guide

Test cases for both the Figure Server and the NachOS Client can be found in the corresponding project directories.

## Compilation

### Figure Server

Navigate to:

```text
figure_server
```

Compile the server using:

```bash
make
```

The provided Makefile automatically compiles all required components.

### NachOS Client

Navigate to:

```text
NachOS/code
```

and execute:

```bash
make
```

This compiles the NachOS environment and all required dependencies.

Next, navigate to:

```text
NachOS/code/test
```

and execute:

```bash
make client
```

This builds the client application.

> Before running the client, make sure to update the server IP address in the source code so that it matches the machine where the server is running.

### Protocol Simulation

The protocol simulation can be found in:

```text
protocol_simulation
```

and can be compiled according to the instructions provided within that directory.

# Execution

## Figure Server

After compilation, start the server using:

```bash
bin/figure_server
```

If all dependencies are configured correctly, the server will start and begin accepting incoming connections.

## NachOS Client

After compiling the client, navigate to:

```text
NachOS/code/userprog
```

and execute:

```bash
./nachos -x ../test/client
```

This launches the client application inside the NachOS environment.

## Protocol Simulation

The protocol simulation can be executed following the instructions included in the:

```text
protocol_simulation
```

directory.

# System Architecture

The final platform combines several areas of computer science:

* Operating Systems
* Computer Networks
* Distributed Systems
* File Systems
* Client-Server Architecture
* Process Management
* Protocol Design

The project demonstrates how these concepts can be integrated into a complete distributed application.
