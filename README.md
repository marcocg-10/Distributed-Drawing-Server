# Distributed Drawing Platform

A distributed client-server platform developed as an integration project for Computer Networks and Operating Systems.

The project combines concepts from:

* Computer Networks
* Operating Systems
* Distributed Systems
* Communication Protocol Design
* File Systems
* Client-Server Architecture
* Service Discovery

The platform evolved incrementally through multiple development stages, starting with protocol design and culminating in a distributed drawing system capable of automatically discovering servers, routing requests, and managing persistent storage.

## Project Evolution

### Stage 1 — Protocol Design and Network Simulation

The first stage focused on designing the communication protocol and validating the network architecture.

**Main components:**

* TCP, UDP, and SSL client implementations
* Protocol specification
* Storage architecture proposal
* Network topology simulation using Packet Tracer
* Multithreaded protocol simulation

**Documentation:**
[Protocol Design and Network Simulation](PrimeraEtapa/README.md)

### Stage 2 — Drawing Server and Extensible File System

The second stage introduced the first version of the drawing server and the extensible file system.

**Main features:**

* Drawing storage and retrieval
* Custom file system implementation
* Updated protocol simulation
* Initial client-server communication

**Documentation:**
[Drawing Server](SegundaEtapa/figure_server/README.md) and [Extensible File System](SegundaEtapa/file_system/README.md)

### Stage 3 — Client-Server Drawing Platform

The third stage expanded the platform by integrating a NachOS client and supporting both HTTP and custom protocol communication.

**Main features:**

* Figure Server
* NachOS Client
* Multi-protocol communication
* Protocol validation environment
* Network infrastructure simulation

**Documentation:**
[Client-Server Drawing Platform](TerceraEtapa/README.md)

### Stage 4 — Distributed Drawing Platform

The final stage transformed the system into a distributed platform with automatic service discovery and inter-server communication.

**Main features:**

* Figure Server
* Fork Server
* Distributed discovery mechanism
* Remote server registry
* Multi-island communication
* Fault detection and handling
* Distributed drawing retrieval

**Documentation:**
[Distributed Drawing Platform](CuartaEtapa/README.md)

## Key Technologies

### Networking

* TCP Sockets
* UDP Sockets
* SSL/TLS
* HTTP
* Custom Communication Protocol

### Operating Systems

* Processes
* fork()
* Thread Management
* Interprocess Communication

### Distributed Systems

* Service Discovery
* Broadcast Communication
* Remote Server Management
* Fault Detection

### Storage

* Custom File System
* Persistent Object Storage

## Learning Outcomes

This project provided practical experience in:

* Protocol design
* Socket programming
* Distributed architectures
* Operating system concepts
* Network infrastructure configuration
* Client-server systems
* File system design
* Service discovery mechanisms

## Course

**Computer Networks and Operating Systems**
University of Costa Rica

Course Website:
https://os.ecci.ucr.ac.cr/ci0123/
