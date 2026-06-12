# Protocol Simulation Guide

This document explains how to build, execute, and interact with the protocol simulation environment.

The simulation models the communication workflow between the system components, including:

* Client
* Fork Server
* Figure Server

Each component runs independently and exchanges messages according to the custom communication protocol developed for the project.

# Building the Simulation

Navigate to the `protocol_simulation` directory and compile the project using:

```bash
make
```

After a successful build, an executable named:

```text
client_app
```

will be generated.

# Running the Simulation

Launch the simulator using:

```bash
./client_app
```

This starts the complete simulation environment and initializes all required components.

# Simulation Startup

When the program starts:

* The Figure Server is initialized.
* The Fork Server is initialized.
* The Client interface is prepared.
* Internal communication channels are established.

The system then waits for client requests.

![Simulation Startup](img/pre.png)

# Viewing the Server Index

The client can request the current index of available drawings stored in the system.

Example:

![Index Request](img/index.png)

The returned index contains the drawings known by the Fork Server and available for retrieval.

# Requesting a Drawing

To retrieve a drawing, the client provides the path of the desired file.

Example:

![Drawing Request](img/cat.png)

In this example, the client requests:

```text
cat.txt
```

The request follows the communication protocol and is forwarded to the Fork Server.

The workflow is as follows:

1. The client formats the request.
2. The request is sent to the Fork Server.
3. The Fork Server searches its index.
4. If a matching drawing exists:

   * The request is forwarded to the Figure Server.
   * The Figure Server returns the drawing.
   * The Fork Server forwards the response to the client.
5. If no matching drawing exists:

   * The Fork Server rejects the request.
   * An error response is sent directly to the client.

Throughout this process, all components generate diagnostic output that illustrates the protocol workflow.

Because the simulation uses concurrent execution, the exact order of messages may vary slightly between runs.

# Example Output

The following image illustrates a successful interaction between the client, Fork Server, and Figure Server.

![Protocol Interaction](img/end.png)

# Ending the Simulation

After completing a request, the client can choose between:

### Continue

Enter:

```text
1
```

to perform another request.

### Exit

Enter:

```text
0
```

to terminate the simulation.

# Graceful Shutdown

When the user exits the simulation:

* The Client terminates.
* The Fork Server shuts down.
* The Figure Server shuts down.
* Internal resources are released.
* Communication channels are closed.

This ensures that all components complete their cleanup procedures correctly before the program exits.
