#include "FileSystemHandler.hpp"

#define DIR_NAME 24
#define DIR_SIZE 32  // APlica para info block y dir size
#define INFO_BLOCK_AMOUNT 16  // Tamaño de salto para llegar a block amount en info block.
#define INFO_DIR_AMOUNT 20  // Tamaño de salto para llegar a dir amount en infoblock.
#define BUFSIZE 4096

FileSystemHandler::FileSystemHandler() {
  this->dirAmount = 0;
  this->blockAmount = 0;
  memset(this->name, '\0', sizeof(this->name));  // Primero inicializamos caracteres a nulos.
  this->fileSystem = "src/FileSystem/filesystem.bin";
  this->initAttr();
}

FileSystemHandler::~FileSystemHandler() {

}

int FileSystemHandler::initAttr(){
  FILE* file = fopen(this->fileSystem, "rb");
  if (!file){
    cout << "No se pudo abrir el file system." << endl;
    return 0;
  }
  fread(this->name, sizeof(char), sizeof(this->name), file);
  fread(&this->blockAmount, sizeof(char), sizeof(this->blockAmount), file);
  fread(&this->dirAmount, sizeof(char), sizeof(this->dirAmount), file);
  fclose(file);
  return 1;
}

void FileSystemHandler::printAvailableFiles(char* serverBuffer) {
  FILE* file = fopen(this->fileSystem, "rb");
  if (!file) {
    strcpy(serverBuffer, "BEGIN/ERROR/No se pudo abrir el sistema de archivos/END");
    return;
  }

  strcpy(serverBuffer, "BEGIN/OK/");

  fseek(file, DIR_SIZE, SEEK_SET);

  bool first = true;

  for (uint32_t i = 0; i < this->dirAmount; ++i) {
    char firstBlock;
    char buffer[DIR_NAME] = {0};

    fread(&firstBlock, sizeof(char), sizeof(firstBlock), file);
    if (firstBlock == '1') {
      fread(buffer, sizeof(char), sizeof(buffer), file);

      if (!first) {
        strcat(serverBuffer, "\n");
      }
      strcat(serverBuffer, buffer);
      first = false;

      fseek(file, MAX_DATA_CHARS - DIR_NAME, SEEK_CUR);
      uint32_t blocksLeft = 0;
      fread(&blocksLeft, sizeof(blocksLeft), 1, file);
      if (blocksLeft > 0) {
        fseek(file, DATA_SIZE * blocksLeft, SEEK_CUR);
      }
    } else {
      fseek(file, DATA_SIZE - 1, SEEK_CUR);  
    }  
  }

  fclose(file);
  strcat(serverBuffer, "/END");
}

bool FileSystemHandler::findFile(const char* name, char* buffer) {
  FILE* file = fopen(this->fileSystem, "rb");

  if (!file){
    cout << "No se pudo abrir el file system." << endl;
    return false;
  }

  int fileFound = this->findFileAux(file, name);

  if(fileFound == 0) {
    fclose(file);
    return false;
  } else {
    this->printDrawing(file, buffer);
    cout << endl;
    fclose(file);
    return true;
  }
}

int FileSystemHandler::findFileAux(FILE* file, const char* name) {
  // Nos saltamos bloque de información 32B.
  fseek(file, DIR_SIZE, SEEK_SET);

  for(uint32_t i = 0; i < this->dirAmount; ++i) {
    char firstBlock;
    char buffer[DIR_NAME];

    fread(&firstBlock, sizeof(char), sizeof(firstBlock), file);
    if (firstBlock == '1') {
      fread(buffer, sizeof(char), sizeof(buffer), file);
      if (strcmp(buffer, name) == 0){
        fseek(file, - DIR_NAME - 1, SEEK_CUR);
        return 1;
      }

      fseek(file, MAX_DATA_CHARS - DIR_NAME, SEEK_CUR);

      uint32_t blocksLeft = 0;
      fread(&blocksLeft, sizeof(blocksLeft), 1, file);
      if (blocksLeft > 0) {
        fseek(file, DATA_SIZE*blocksLeft, SEEK_CUR);
      }
    } else {
      fseek(file, DATA_SIZE - 1, SEEK_CUR);  
    }  
  }
  return 0;
}

void FileSystemHandler::printDrawing(FILE* file, char* buffer){
  char firstBlock;
  char chars[MAX_DATA_CHARS];
  char name[DIR_NAME];
  char charsAfterName[MAX_DATA_CHARS - DIR_NAME];
  uint32_t blocksLeft = 0;
  bool drawingNotFinished = true;
  while (drawingNotFinished) {
    fread(&firstBlock, sizeof(char), 1, file);
    if(firstBlock == '1'){
      fread(name, sizeof(char), sizeof(name), file);
      fread(charsAfterName, sizeof(char), sizeof(charsAfterName), file);
      size_t destLen = strlen(buffer);

      for (size_t i = 0; i < MAX_DATA_CHARS - DIR_NAME && destLen < BUFSIZE; ++i) {
          buffer[destLen++] = charsAfterName[i];
      }
    } else {
      fread(&chars, sizeof(char), sizeof(chars), file);
      size_t destLen = strlen(buffer);

      for (size_t i = 0; i < MAX_DATA_CHARS && destLen < BUFSIZE; ++i) {
          buffer[destLen++] = chars[i];
      }
    }
    fread(&blocksLeft, sizeof(uint32_t), 1, file);
    if (blocksLeft == 0) {
      drawingNotFinished = false;
    }
  }
}

void FileSystemHandler::printDataBlock(char* buffer, bool firstBlock, char* serverBuffer) {
  for(int i = 0; i < MAX_DATA_CHARS; i++) {
    if(firstBlock == true && i == DIR_NAME){
      cout << endl;
    }
    cout << buffer[i];
  }
}

// void FileSystemHandler::handleFileSystem() {
//   bool  notFinished = true;
//   while(notFinished) {
    
//     char answer[DIR_SIZE];
//     cout << "Digite 1 para buscar un dibujo, digite 2 para añadir un dibujo: ";
//     cin >> answer;
//     if(strcmp("1", answer) == 0) {
//       this->printAvailableFiles();
//       cout << "Ingrese el nombre del dibujo que quiere ver: ";
//       cin >> answer;
//       this->findFile(answer);
//     } else if (strcmp("2", answer) == 0) {
//       this->addFile();
//     } else {
//       cout << "Opción inválida. Intente de nuevo."<< endl;
//       continue;
//     }
  
//     cout << "¿Desea buscar dibujo o añadir un dibujo? Digite 0 para NO,"
//           " cualquier otra cosa para SÍ: ";
//       cin >> answer;
//     if(strcmp("0", answer) == 0) {
//       notFinished = false;
//     }
//   }
// }

int FileSystemHandler::addFile() {
  char path[DATA_SIZE];
  char filename[DATA_SIZE];
  int gotData = this->getNewFileData(path, filename);
  if (gotData == 0){
    cout << "No se pudo obtener datos de nuevo archivo." << endl;
    return 0;
  }
  // Abrimos file system en lectura y escritura para no borrar todo
  FILE* file = fopen("filesystem.bin", "r+b");
  if(!file) {
    cout << "No se pudo abrir archivo con dibujo" << endl;
    return 0;
  }

  vector<Data> dataBlocks = this->readNewDrawing(filename, path);
  
  if (dataBlocks.empty()) {
    cerr << "No se pudo guardar dibujo " << endl;
    return 0;
  }
  int error = this->writeNewFile(file, dataBlocks);
  if (error == 0) {
    cerr << "No se pudo guardar dibujo " << endl;
    return 0;
  }

  fclose(file);

  return 1;
}

int FileSystemHandler::getNewFileData(char* path, char* filename) {
  FILE* file = fopen(this->fileSystem, "rb");
  if(!file) {
    cout << "No se pudo abrir archivo con dibujo" << endl;
    return 0;
  }
  std::regex filenamePattern(R"(Disk-01\/.+\.txt)");
  std::regex pathPattern(R"((.*/)?[^/]+\.txt)");
  bool patternIncorrect = true;

  while(patternIncorrect){
    cout << "Ingrese la ruta a un archivo de texto con dibuto desde el punto actual hacia el dibujo: ";
    cin >> path;
    if (std::regex_match(path, pathPattern)) {
      patternIncorrect = false;
      path[strcspn(path, "\n")] = '\0';  // Se reemplaza cambio de línea con nulo.
    } else {
      cout << "No es un archivo válido. Formato: Ruta/a/su/dibujo.txt\n";
    }
  }

  patternIncorrect = true;
  while(patternIncorrect){
    cout << "Ingrese el nombre que desea ponerle al archivo (Ej. Disk-01/nombre.txt): ";
    cin >> filename;
    int exists = findFileAux(file, filename);
    if (exists == 1){
      cout << "Ya existe ese archivo, intente de nuevo. Formato: Disk-01/nombre.txt\n";
      continue;
    }
    if (std::regex_match(filename, filenamePattern)) {
      patternIncorrect = false;
      filename[strcspn(filename, "\n")] = '\0';  // Se reemplaza cambio de línea con nulo.
    } else {
      cout << "Nombre de archivo inválido. Formato: Disk-01/nombre.txt\n";
    }
  }
  fclose(file);
  return 1;
}

vector<Data> FileSystemHandler::readNewDrawing(char* filename, char* path) {
  vector<Data> dataBlocks;
  cout<<"LEYENDO " << path << endl; 
  FILE* drawingFile = fopen(path, "r");
  if (!drawingFile) {
    cerr << "No se pudo abrir " << path << "." << endl;
    return dataBlocks;
  }

  bool fileNotCompleted = true;
  int blocksPerDir = 0;
  bool firstBlock = false;
  while(fileNotCompleted) {
    int fileCompleted = 0;
    if(blocksPerDir == 0) {
      firstBlock = true;
    } else {
      firstBlock = false;
    }
    Data dataBlock(firstBlock, filename);
    fileCompleted = dataBlock.saveDrawing(drawingFile);
    dataBlocks.push_back(dataBlock);
    ++this->blockAmount;
    ++blocksPerDir;
    
    if (fileCompleted == 1) {
      fileNotCompleted = false;
    }
  }
  this->updateBlocksLeft(dataBlocks, blocksPerDir);

  fclose(drawingFile);
  return dataBlocks;
}

int FileSystemHandler::writeNewFile(FILE* file, vector<Data> data) {
  if (data.empty()) {
    cout << "No hay datos para escribir." << endl;
    return 0;
  }

  ++this->dirAmount;
  // Primero actualizamos la cantidad de bloques y directorios en infoblock.
  fseek(file, INFO_BLOCK_AMOUNT, SEEK_SET);
  fwrite(&this->blockAmount, sizeof(uint32_t), 1, file);
  fwrite(&this->dirAmount, sizeof(uint32_t), 1, file);

  // Nos saltamos los bloques 0 y de directorios desde el principio
  fseek(file, 0, SEEK_END);
  
  for (uint32_t i = 0; i < data.size(); ++i) {
    data[i].writeBin(file);
  }

  return 1;
}

void FileSystemHandler:: updateBlocksLeft(vector<Data>& data, int blocks) {
  for (size_t i = 0; i < data.size(); i++) {
    data[i].setBlocksLeft(--blocks);
  }
}
