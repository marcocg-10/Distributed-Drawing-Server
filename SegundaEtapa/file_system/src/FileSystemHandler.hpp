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
#include "FileSystemLoader.hpp"

using namespace std;

class FileSystemHandler {
  private:
    uint32_t dirAmount;
    uint32_t blockAmount;
    char name[16];
    const char* fileSystem;

  public:
    /**
     * @brief Construct a new File System Handler object.
     * 
     */
    FileSystemHandler();

    /**
     * @brief Destroy the File System Handler object
     * 
     */
    ~FileSystemHandler();

    /**
     * @brief Initiates attributes for FileSystemHandler, reads from fs.
     * 
     * @return int 1 for succer, 0 otherwise.
     */
    int initAttr();

    /**
     * @brief Prints the name of the available files inside the filesystem.
     * 
     */
    void printAvailableFiles();

    /**
     * @brief Finds the file specified in the parameter name and prints it.
     * 
     * @param name Name of the file that wants to be found.
     */
    void findFile(char* name);

    /**
     * @brief Auxiliar method for findFile that goes through the filesystem.
     * 
     * @param file File that contains file system.
     * @param name Name of the file.
     * @return int 1 on succes, 0 otherwise.
     */
    int findFileAux(FILE* file, char* name);

    /**
     * @brief Prints drawing.
     * 
     * @param file File with filesystem.
     */
    void printDrawing(FILE* file);

    /**
     * @brief Prints a data block.
     * 
     * @param buffer Buffer with the datablock.
     * @param firstBlock Bool that determines if the block contains file name or
     * not.
     */
    void printDataBlock(char* buffer, bool firstBlock);

    /**
     * @brief Main method that handles looking for drawings and adding drawings.
     * 
     */
    void handleFileSystem();

    /**
     * @brief Handles adding a file into the file system.
     * 
     * @return int 1 on succes, 0 otherwise.
     */
    int addFile();

    /**
     * @brief Get the New File data.
     * 
     * @param path Path to the file that contains new drawing.
     * @param filename Filename of the new drawing.
     * @return int int 1 on succes, 0 otherwise.
     */
    int getNewFileData(char* path, char* filename);

    /**
     * @brief Read new drawing.
     * 
     * @param filename The new file's name.
     * @param path Path to the drawing's file, to import into the filesystem.
     * @return vector<Data> Vector containing the data blcoks necessary for
     * storing drawing.
     */
    vector<Data> readNewDrawing (char* filename, char* path);

    /**
     * @brief Adds new drawing to file system.
     * 
     * @param file Filesystem.
     * @param dataBlocks Data block vector containing drawing.
     * @return int int 1 on succes, 0 otherwise.
     */
    int writeNewFile(FILE* file, vector<Data> dataBlocks);

    /**
     * @brief Updates the attribute blocksLeft on a vector of Data Blocks.
     * 
     * @param data vector of Data Blocks to update.
     * @param blocks amount of blocks that drawing inside vector uses.
     */
    void updateBlocksLeft(vector<Data>& data, int blocks);
};

#endif