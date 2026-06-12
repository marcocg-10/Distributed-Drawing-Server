# Distributed Drawing Platform

# System Overview

The Distributed Drawing Platform is a distributed client-server system designed to store, discover, and retrieve drawing objects across multiple interconnected servers.

The platform combines:

* A custom communication protocol
* A distributed discovery mechanism
* A custom file system
* Client-server communication
* Multi-process server architecture
* Public and private network support

The system allows clients to request drawings regardless of which server currently stores them. Through automatic server discovery and communication, drawing data can be located and retrieved transparently.

# Core Components

## Figure Server

The Figure Server is responsible for storing and serving drawing objects using the project's custom file system.

The server supports two communication interfaces:

* HTTP requests
* Custom protocol requests

Both interfaces are implemented through dedicated request handlers while sharing the same process architecture.

### Responsibilities

* Store drawing objects
* Serve drawing data
* Respond to Fork Server requests
* Broadcast availability information
* Synchronize drawing metadata with newly discovered Fork Servers

When a new Fork Server appears on the network, the Figure Server broadcasts its information so that the new node can establish communication automatically.

## Fork Server

The Fork Server acts as an intermediary layer between clients and Figure Servers.

Clients never communicate directly with Figure Servers. Instead, requests are routed through a Fork Server.

### Responsibilities

* Accept client connections
* Maintain a registry of remote servers
* Discover servers automatically
* Manage public and private network interfaces
* Retrieve drawings from remote islands
* Detect disconnected servers
* Route requests to the appropriate Figure Server

Each Fork Server maintains a collection of `RemoteServer` objects representing the currently connected Figure Servers.

If a server disconnects, the Fork Server automatically removes it from its registry to prevent invalid requests.

## Client Application

The client provides an interactive command-line interface that allows users to request drawings from the distributed platform.

The client continues running until the user enters:

```text
exit
```

A request consists of:

* Drawing name
* Fork Server address
* Fork Server port

The client then communicates with the Fork Server to retrieve the requested drawing.

## File System

The File System component manages the persistent storage of drawing objects.

Its responsibilities include:

* Storage organization
* Data persistence
* Object retrieval
* Space management

Additional implementation details are available in:

```text
figure_server/src/FileSystem/README.md
```

## Communication Protocol

The protocol specification is located in:

```text
protocol
```

The protocol defines:

* Message formats
* Object discovery procedures
* Synchronization mechanisms
* Error handling
* Connection lifecycle management

## Network Infrastructure

The `switches_config` directory contains the networking infrastructure used during development and testing.

Included resources:

* Packet Tracer topology
* Layer 2 switch configuration
* Layer 3 switch configuration
* Six-island laboratory network model

This environment was used to validate communication between distributed system components.

# User Guide

## Compilation

### Fork Server

Navigate to:

```text
figure_server
```

Compile the Fork Server using:

```bash
make fork
```

### Figure Server

Navigate to:

```text
figure_server
```

Compile the Figure Server using:

```bash
make server
```

### Client

Navigate to:

```text
figure_server
```

Compile the client application using:

```bash
make client
```

# Execution

## Fork Server

Start the Fork Server using:

```bash
bin/fork
```

The server will begin listening for clients and discovering Figure Servers on the network.

## Figure Server

Start the Figure Server using:

```bash
bin/server
```

The server will begin advertising itself and serving drawing requests.

## Client

Execute the client using:

```bash
bin/client <hostname> <port>
```

Where:

* `<hostname>` is the Fork Server address.
* `<port>` is the Fork Server listening port.

Example:

```bash
bin/client 192.168.1.10 8080
```

# Service Discovery

One of the key features of the platform is automatic service discovery.

When:

* A new Figure Server joins the network.
* A new Fork Server starts.
* A server disconnects.

the system automatically updates its internal state and propagates the required information to maintain consistency.

This allows clients to access resources without requiring manual server registration.

# Fault Tolerance

The platform detects server disconnections and automatically removes unavailable nodes from the active server registry.

This prevents requests from being routed to unreachable servers and improves overall system reliability.

# Technologies and Concepts

The project integrates concepts from several areas of computer science:

* Operating Systems
* Computer Networks
* Distributed Systems
* Service Discovery
* Process Management
* File Systems
* Client-Server Architecture
* Broadcast Communication
* Fault Detection