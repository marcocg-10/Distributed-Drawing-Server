#include <cstdint>
#include <iostream>
#include <cstring>
#include <string.h>
#include <vector>

#include "Data.hpp"
#include "InfoBlock.hpp"
#include "FileSystemLoader.hpp"
#include "FileSystemHandler.hpp"

using namespace std;

int main( int argc, char * argv[] ) {

  // Comentado porque solo se necesita correr a la hora de crear el filesystem.
  // o si se le hacen cambios.
  FileSystemLoader fileSystem;
  fileSystem.loadFileSystem("../aArt/index.txt");

  FileSystemHandler files;
  files.handleFileSystem();
  return 0;
}