# Testing Guide

This document describes the validation scenarios used to test the Figure Server and Client applications.

Unless otherwise specified, every test begins by launching the Figure Server.

![Start Server](img/startServer.png)

# Test Scenario 1 — HTTP Interface

This scenario validates the HTTP interface exposed by the Figure Server using a standard web browser.

The objective is to verify that the server correctly handles resource navigation and drawing retrieval through HTTP requests.

## Root Endpoint

### Request

```http
GET /
```

This endpoint displays the list of mounted file systems available on the server.

In the current configuration, only one file system is mounted:

```text
Disk-01
```

![GET /](img/getHTTP.png)

## File System Listing

### Request

```http
GET /Disk-01
```

This endpoint displays all drawings currently stored within the selected file system.

![GET /Disk-01](img/getDisk-01.png)

## Drawing Retrieval

### Request

```http
GET /Disk-01/linux.txt
```

This endpoint retrieves and displays the contents of a specific drawing.

Although this example uses:

```text
linux.txt
```

the same mechanism applies to any drawing stored within the file system.

![GET /Disk-01/linux.txt](img/getDisk-01linux.png)

# Test Scenario 2 — Custom Protocol Interface

This scenario validates communication through the project's custom protocol using the client application.

All requests must follow the protocol format:

```text
BEGIN/.../END
```

## List Available Objects

### Request

```text
BEGIN/OBJECTS/END
```

This command returns the complete list of available drawings stored on the server.

The server returns the full path of each drawing because this information is required for subsequent retrieval requests.

![OBJECTS Command](img/objects.png)

## Retrieve a Drawing

### Request

```text
BEGIN/GET/Disk-01/squirtle.txt/END
```

This command retrieves the requested drawing.

Any drawing returned by the previous `OBJECTS` command may be requested using the same format.

![GET Drawing](img/squirtle.png)

## Invalid Requests

### Request

```text
GET/Disk-01/sonic.txt
```

This example demonstrates an invalid protocol request.

Possible causes include:

* Invalid command
* Incorrect protocol format
* Nonexistent drawing

The server generates an error response appropriate to the specific failure condition.

![Invalid Request](img/failure.png)

# Test Scenario 3 — HTTP Requests Through the Client

This scenario validates HTTP requests generated directly from the client application rather than through a web browser.

All requests must follow the standard HTTP format:

```http
GET /... HTTP/1.1
```

## Root Endpoint

### Request

```http
GET / HTTP/1.1
```

Returns the list of mounted file systems available on the server.

![Client GET Root](img/clientegetHTTP.png)

## File System Listing

### Request

```http
GET /Disk-01/ HTTP/1.1
```

Returns the drawings stored within the selected file system.

![Client GET Disk](img/clientegetDisk-01.png)

## Drawing Retrieval

### Request

```http
GET /Disk-01/sid.txt HTTP/1.1
```

Returns the contents of the requested drawing.

The same request format can be used for any drawing stored within the selected file system.

![Client GET Drawing](img/getDisk-01sid.png)

# Application Shutdown

## Figure Server

To terminate the server gracefully, press:

```text
Ctrl + C
```

The server will:

* Close active connections.
* Shut down cleanly.
* Broadcast the UDP notification defined by the protocol.

## Client

To terminate the client application, enter:

```text
EXIT
```

The client will close its connection and terminate normally within the NachOS environment.