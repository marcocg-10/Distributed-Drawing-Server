#ifndef FILE_SYSTEM_HANDLER_HPP
#define FILE_SYSTEM_HANDLER_HPP

#include <cstdint>
#include <iostream>
#include <cstring>
#include <string.h>
#include <vector>
#include <regex>

#include "InfoBlock.hpp"
#include "Data.hpp"

using namespace std;

class FileSystemHandler {
 private:
  uint32_t dirAmount;      ///< Number of directory entries currently in the system.
  uint32_t blockAmount;    ///< Total number of blocks used in the system.
  char name[16];           ///< Name of the file system (usually set at creation).
  const char* fileSystem;  ///< Path to the binary file representing the file system.

 public:
  /**
   * @brief Default constructor that initializes attributes and attempts to read the info block.
   *
   * Automatically tries to open the binary file system and extract header data.
   */
  FileSystemHandler();

  /**
   * @brief Destructor. (Currently does not perform any specific cleanup.)
   */
  ~FileSystemHandler();

  /**
   * @brief Initializes internal attributes by reading the file system's info block.
   * @return 1 if the file system was successfully opened and read; 0 if an error occurred.
   */
  int initAttr();

  /**
   * @brief Populates a buffer with the list of available file names in the system.
   *
   * @param buffer The character array where the result will be stored.
   */
  void printAvailableFiles(char* buffer);

  /**
   * @brief Searches for a file by name and loads its contents into a buffer
   *        if found.
   *
   * @param name Name of the file (drawing) to search.
   * @param buffer Character buffer to store the file's content.
   */
  bool findFile(const char* name, char* buffer);

  /**
   * @brief Auxiliary function that looks for a file with the given name
   *        inside the binary system.
   *
   * @param file Pointer to the already opened binary file.
   * @param name Name of the file to find.
   * @return 1 if the file was found; 0 if not found.
   */
  int findFileAux(FILE* file, const char* name);

  /**
   * @brief Reads all blocks of a drawing and concatenates their content into
   *        a buffer.
   *
   * @param file Binary file pointer.
   * @param buffer Destination buffer for the drawing content.
   */
  void printDrawing(FILE* file, char* buffer);

  /**
   * @brief Prints the content of a single data block into the buffer.
   *
   * @param buffer The raw block buffer read from the file.
   * @param firstBlock Indicates if this is the first block of the file (contains metadata).
   * @param serverBuffer Currently unused. Reserved for future improvements.
   */
  void printDataBlock(char* buffer, bool firstBlock, char* serverBuffer);

  /**
   * @brief Adds a new drawing to the file system from a text file.
   *
   * @return 1 if the operation succeeded; 0 if there was an error.
   */
  int addFile();

  /**
   * @brief Prompts the user to enter the path to the source file and the filename to use in the system.
   *
   * @param path Output buffer to hold the path to the source file.
   * @param filename Output buffer to hold the filename to store in the system.
   * @return 1 if the data was successfully captured; 0 otherwise.
   */
  int getNewFileData(char* path, char* filename);

  /**
   * @brief Not implemented. Reserved for retrieving the path only (if split input is desired).
   * @return A char pointer (currently returns nullptr or undefined).
   */
  char* getNewFilePath();

  /**
   * @brief Not implemented. Reserved for retrieving the filename only (if split input is desired).
   * @return A char pointer (currently returns nullptr or undefined).
   */
  char* getNewFilename();

  /**
   * @brief Converts a plain text file (containing a drawing) into a vector of Data blocks.
   *
   * @param filename The name under which the drawing will be stored in the system.
   * @param path The full path to the plain text file containing the drawing.
   * @return A vector of Data objects representing the drawing.
   */
  vector<Data> readNewDrawing(char* filename, char* path);

  /**
   * @brief Writes all the data blocks of a drawing to the binary file system.
   *
   * @param file File pointer opened in update mode.
   * @param data Vector of Data blocks to write.
   * @return 1 on success; 0 on failure.
   */
  int writeNewFile(FILE* file, vector<Data> data);

  /**
   * @brief Updates the `blocksLeft` field of each Data block to reflect
   *        remaining blocks.
   *
   * @param data Vector of Data blocks to update.
   * @param blocks Total number of blocks that form the drawing.
   */
  void updateBlocksLeft(vector<Data>& data, int blocks);
};

#endif
