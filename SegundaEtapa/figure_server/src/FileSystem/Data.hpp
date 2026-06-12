#ifndef DATA_HPP
#define DATA_HPP

#include <cstdint>
#include <iostream>
#include <cstring>
#include <string.h>

using namespace std;

// Maximum number of characters that can be stored in the `chars` array (drawing content)
#define MAX_DATA_CHARS 251

// Total size of each data block in bytes
#define DATA_SIZE 256

// Maximum allowed length for file (drawing) names
#define MAX_FILE_NAME 24

class Data {
 public:
  char firstBlock;             ///< Indicates whether this is the first block of the drawing ('1') or not ('0')
  char chars[MAX_DATA_CHARS];  ///< Buffer that holds part of the ASCII drawing (and filename if first block)
  uint32_t blocksLeft;         ///< Number of blocks left (excluding this one) for the complete drawing
  char name[MAX_FILE_NAME];    ///< Name of the drawing (only used in the first block)

 public:
  /**
   * @brief Constructor that initializes a Data block.
   * @param firstBlock Whether this block is the first one (true/false).
   * @param filename The name of the drawing.
   */
  Data(bool firstBlock, char* filename);

  /**
   * @brief Destructor (currently does nothing, but included for completeness).
   */
  ~Data();

  /**
   * @brief Reads drawing characters from a plain text file and stores them in
   *        the buffer.
   *
   * @param file Pointer to the source plain-text drawing file.
   * @return 1 if the entire block was filled or end-of-file was reached, 0
   *         if there are still unread characters.
   */
  int saveDrawing(FILE* file);

  /**
   * @brief Sets the number of remaining blocks that follow this one in the drawing.
   *
   * @param blocksLeft Number of remaining blocks to complete the drawing.
   */
  void setBlocksLeft(uint32_t blocksLeft);

  /**
   * @brief Returns the name stored in the block (used only in the first block).
   * @return Pointer to the name string.
   */
  char* getName();

  /**
   * @brief Prints the contents of the block to the console.
   *
   * Shows the ASCII drawing portion and how many blocks are left to complete it.
   */
  void print();

  /**
   * @brief Writes the entire block to the binary file system.
   *
   * This includes writing the block type, drawing content, and metadata.
   *
   * @param file Pointer to the binary file system opened in write/update mode.
   */
  void writeBin(FILE* file);
};

#endif
