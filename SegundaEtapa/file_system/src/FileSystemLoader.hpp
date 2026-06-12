#ifndef FILE_SYSTEM_LOADER_HPP
#define FILE_SYSTEM_LOADER_HPP

#include <cstdint>
#include <iostream>
#include <cstring>
#include <string.h>
#include <vector>

#include "InfoBlock.hpp"
#include "Data.hpp"

using namespace std;

#define MAX_FILES 8


class FileSystemLoader {
  private:
    InfoBlock* infoBlock;
    vector<vector<Data>> drawings;
    int blockCount;
    int dirCount;

  public:
    /**
     * @brief Construct a new File System Loader object
     * 
     */
    FileSystemLoader();

    /**
     * @brief Destroy the File System Loader object
     * 
     */
    ~FileSystemLoader();

    /**
     * @brief Loads information for file system into data structures like Data 
     * and InfoBlock.
     * 
     * @param indexFile File that contains indexes of drawings to load.
     * @return int 1 on succes, 0 otherwise.
     */
    int loadFileSystem(char* indexFile);

    /**
     * @brief Reads directories from file.
     * 
     * @param file Index file.
     * @return int 1 on succes, 0 otherwise.
     */
    int readDirectories(FILE* file);

    /**
     * @brief Reads drawings and stores them into Data blocks.
     * 
     * @return int 1 on succes, 0 otherwise.
     */
    int readDrawings();

    /**
     * @brief Updates the attribute blocksLeft on a vector of Data Blocks.
     * 
     * @param data vector of Data Blocks to update.
     * @param blocks amount of blocks that drawing inside vector uses.
     */
    void updateBlocksLeft(vector<Data>& data, int blocks);


    /**
     * @brief Writes the data structures loaded into a file system binary.
     * 
     * @return int 1 on succes, 0 otherwise.
     */
    int writeFileSystem();

};

#endif