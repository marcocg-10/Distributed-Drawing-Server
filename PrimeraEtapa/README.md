# Protocol Design and Network Simulation

# Project Components

This stage of the project focuses on the design, validation, and simulation of the communication protocol and network architecture that will serve as the foundation for subsequent development phases.

## Client Socket

The `client_socket` directory contains the client-side networking implementation.

The client supports multiple communication methods, including:

* TCP sockets
* UDP sockets
* SSL/TLS connections

This component was developed to evaluate different transport mechanisms and validate the protocol under multiple communication scenarios.

## Documentation

The `docs` directory contains the project's technical design documentation, including:

* Communication protocol specification
* Data storage architecture proposal
* Design decisions and implementation rationale

These documents define the core architecture that guides the later stages of development.

## Network Topology Simulation

The `packet_tracer` directory contains the Packet Tracer network model used to simulate the system architecture and validate network connectivity.

The topology represents the communication flow between system components interconnected through a switching infrastructure.

## Protocol Simulation

The `protocol_simulation` directory contains a functional simulation of the proposed communication protocol.

The simulation is implemented using three independent execution entities:

* Client
* Fork
* Server

This environment allows protocol validation before integration into the complete system.

# User Guide

## Compilation

The following sections describe how to compile each project component.

### Client Socket

Navigate to the `client_socket` directory and execute:

```bash
make
```

This command compiles all available test cases.

The desired test case is selected during execution.

### Protocol Simulation

Navigate to the `protocol_simulation` directory and execute:

```bash
make
```

This command compiles all files required for the protocol simulation environment.

## Execution

### Client Socket

After compilation, the following test cases are available:

* `test001`
* `test002`
* `test003`

Execute a test case using:

```bash
./bin/test00x.out
```

where `x` corresponds to the desired test case.

Examples:

```bash
./bin/test001.out
```

```bash
./bin/test002.out
```

```bash
./bin/test003.out
```

### Protocol Simulation

To execute the protocol simulation:

```bash
./client_app
```

The application will start automatically and guide the user through the simulation workflow via the command line interface.

# Learning Objectives

This stage explores several fundamental concepts in networking and operating systems, including:

* Socket programming
* TCP and UDP communication
* Secure communication using SSL/TLS
* Communication protocol design
* Network topology modeling
* Multithreaded client-server interactions
* System architecture planning
