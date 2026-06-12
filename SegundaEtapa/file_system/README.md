# Extensible File System Design

## Overview

This document describes the design and implementation of a custom extensible file system developed for the Distributed Drawing Platform project.

The file system is responsible for storing ASCII-art drawings in a binary storage format while supporting:

* Persistent storage
* Dynamic file insertion
* File lookup by name
* Efficient space management
* Extensible storage capacity

The current design is an evolution of a previous storage model, introducing metadata management and support for runtime expansion.

# Storage Architecture

The file system is stored entirely within a binary file.

To simplify storage management, the binary file begins with a mandatory metadata block that contains information about the overall structure of the file system.

The design is based on two primary components:

* Global Information Block
* Data Blocks

## Global Information Block

The Global Information Block is always located at the beginning of the binary file.

**Size:** 32 bytes

| Field           | Size (Bytes) | Description                    |
| --------------- | -----------: | ------------------------------ |
| Disk Name       |           16 | Name of the virtual disk       |
| Total Blocks    |            4 | Total storage capacity         |
| Directory Count |            4 | Number of stored directories   |
| Directory Block |            4 | First directory block location |
| Data Block      |            4 | First data block location      |

## Data Blocks

Data Blocks contain the actual drawing data.

Each block stores a portion of an ASCII-art drawing and metadata used for reconstruction.

**Size:** 256 bytes

| Field             | Size (Bytes) | Description                                               |
| ----------------- | -----------: | --------------------------------------------------------- |
| Contains Filename |            1 | Indicates whether this block stores a filename            |
| Drawing Data      |          251 | Drawing content                                           |
| Remaining Blocks  |            4 | Number of additional blocks belonging to the same drawing |

If the drawing exceeds 251 bytes, additional blocks are used.

The `Remaining Blocks` field indicates how many consecutive blocks are required to reconstruct the complete drawing.

If the drawing fits within a single block, this value is set to:

```text
0
```

# File System Structure

The file system is composed of:

1. A Global Information Block.
2. A sequence of Data Blocks.

Each Data Block contains drawing data and metadata that allows the system to reconstruct files spanning multiple blocks.

## Expandable Storage

One of the primary goals of the design is expandability.

New drawings can be added dynamically without rebuilding the entire file system.

To add a drawing, the user provides:

* A path to a text file containing the drawing.
* A unique drawing name.

If both values are valid, the drawing is appended to the file system and the metadata is updated accordingly.

# File System Layout

For illustration purposes, the following diagram assumes a maximum of five directories.

The actual implementation does not impose this limitation.

Each block is stored immediately after the previous one within the binary file.

![File System Layout](docs/filesystem.svg)

# System Workflow

The file system can optionally be initialized using a `FileSystemLoader`.

The loader is responsible for creating or updating the binary file system image.

## FileSystemLoader

The loader receives:

* Global Information Blocks
* Directory Blocks
* Data Blocks

It reads drawing files and directory information from external sources and formats them according to the file system specification.

The resulting binary image is written to:

```text
filesystem.bin
```

In the current version of the project, the loader is only required when:

* Creating a new file system.
* Updating existing storage data.

For normal execution, the generated file system image is reused.

## FileSystemHandler

The `FileSystemHandler` is responsible for interacting with the binary file system during runtime.

All information is loaded directly from:

```text
filesystem.bin
```

The handler provides an interactive interface that allows users to:

* Browse stored drawings
* Retrieve drawings
* Add new drawings

# Program Workflow

## 1. Main Menu

The user is presented with two options:

1. View an existing drawing.
2. Add a new drawing.

## 2. Listing Drawings

When the user selects the drawing retrieval option:

* The system scans all Data Blocks containing filenames.
* Available drawing names are displayed.
* Navigation is performed using file offsets calculated through `fseek()`.

## 3. Drawing Retrieval

After selecting a valid drawing:

* The system locates the corresponding Data Block.
* Drawing data is loaded.
* Additional blocks are read if necessary.
* The complete drawing is displayed.

## 4. Invalid Requests

If the requested drawing does not exist, an error message is displayed.

## 5. Adding New Drawings

When adding a drawing:

1. The user provides a path to a text file.
2. The user specifies a drawing name.
3. The drawing is appended to the file system.
4. Metadata is updated.

The following values are modified:

* Total Blocks
* Directory Count

## 6. Continue or Exit

The user is asked whether another operation should be performed.

If yes:

* Return to Step 1.

Otherwise:

* Terminate the program.

# Building and Running

## Compilation

Navigate to:

```bash
SecondStage/file_system/src
```

Compile the project using:

```bash
make
```

## Execution

Run the program using:

```bash
./programa
```

The application will guide the user through the available operations.

# Usage Examples

## Retrieving a Drawing

### Display Available Drawings

![Drawing List](docs/PedirDibujo.png)

![Available Drawings](docs/Lista.png)

### Select a Drawing

![Drawing Output](docs/Dibujo.png)

## Adding a Drawing

### Provide a File Path

![Add Drawing](docs/AnadirDibujo.png)

### Choose a Name

The drawing name:

* Must be unique.
* Cannot exceed 24 characters.

![Drawing Name](docs/NombreNuevo.png)

### Verify Storage

![Verify Drawing](docs/VerNuevoDibujo.png)

![Stored Drawing](docs/NuevoDibujo.png)

## Exiting the Program

Enter:

```text
0
```

to exit the application.

Any other value continues execution.

![Exit Menu](docs/Salir.png)
