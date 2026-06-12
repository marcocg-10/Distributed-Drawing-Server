#ifndef INFO_BLOCK_HPP
#define INFO_BLOCK_HPP

#include <cstdint>
#include <iostream>
#include <cstring>
#include <string.h>

using namespace std;

// Maximum name length for the InfoBlock (16 characters including null terminator)
#define INFO_BLOCK_NAME 16

class InfoBlock {
 public:
  /**
   * @brief Name of the filesystem or disk. Stored as a fixed-length array of 
   *        16 characters.
   */
  char name[INFO_BLOCK_NAME];

  /**
   * @brief Total number of blocks in the filesystem.
   */
  uint32_t blockAmount;

  /**
   * @brief Total number of directories in the filesystem.
   */
  uint32_t dirAmount;

  /**
   * @brief Index of the first block used for storing directory information.
   */
  uint32_t firstDirBlock;

  /**
   * @brief Index of the first block used for storing file data.
   */
  uint32_t firstDataBlock;

 public:
  /**
   * @brief Constructor that initializes the InfoBlock with a name.
   * @param name Name of the filesystem.
   */
  InfoBlock(char* name);

  /**
   * @brief Default constructor that zeroes out all fields.
   */
  InfoBlock();

  /**
   * @brief Destructor.
   */
  ~InfoBlock();

  /**
   * @brief Get the name of the filesystem.
   * @return Pointer to the internal name character array.
   */
  char* getName();

  /**
   * @brief Get the total number of blocks.
   * @return Number of blocks in the filesystem.
   */
  uint32_t getBlockAmount();

  /**
   * @brief Get the index of the first directory block.
   * @return Index of the first directory block.
   */
  uint32_t getFirstDirBlock();

  /**
   * @brief Get the index of the first data block.
   * @return Index of the first data block.
   */
  uint32_t getFirstDataBlock();

  /**
   * @brief Set the number of directories in the filesystem.
   * @param dirAmount New number of directories.
   */
  void setDirAmount(uint32_t dirAmount);

  /**
   * @brief Updates all main fields of the InfoBlock at once.
   * @param blockAmount Total number of blocks.
   * @param firstDirBlock Index of the first directory block.
   * @param firstDataBlock Index of the first data block.
   * @param dirAmount Total number of directories.
   */
  void updateInfoBlock(uint32_t blockAmount, uint32_t firstDirBlock,
                        uint32_t firstDataBlock, uint32_t dirAmount);

  /**
   * @brief Writes the contents of the InfoBlock to a binary file.
   * @param file Pointer to an open file (in binary write mode).
   */
  void writeBin(FILE* file);

  /**
   * @brief Reads the contents of an InfoBlock from a binary file.
   * @param file Pointer to an open file (in binary read mode).
   */
  void readBin(FILE* file);

  /**
   * @brief Prints the contents of the InfoBlock to the console.
   */
  void print();
};

#endif // INFO_BLOCK_HPP

