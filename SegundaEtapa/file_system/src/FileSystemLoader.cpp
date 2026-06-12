#include "FileSystemLoader.hpp"

FileSystemLoader::FileSystemLoader() {
  this->infoBlock = new InfoBlock("Disk-01/");
  this->blockCount = 1;  // Con el infoblock
  this->dirCount = 0;
}

FileSystemLoader::~FileSystemLoader() {
  delete this->infoBlock;
}

int FileSystemLoader::loadFileSystem(char* indexFile) {
  FILE* index = fopen(indexFile, "r");
  if (!index){
    cerr << "Error al abrir archivo de índice." << endl;
    return 0;
  }

  
  readDirectories(index);
  fclose(index);

  readDrawings();
  
  this->infoBlock->updateInfoBlock(this->blockCount, 0, 0, this->dirCount);

  int error = writeFileSystem();
  if(error==0){
    return 0;
  }
  return 1;
}

int FileSystemLoader::readDirectories(FILE* file) {
  char buffer[256];
  while (fgets(buffer, sizeof(buffer), file)) {
    buffer[strcspn(buffer, "\n")] = '\0';  // Se reemplaza cambio de línea con nulo.
    
    // Si la línea leída se pasa de 24 chars se salta.
    if (strlen(buffer) > MAX_FILE_NAME) {
      continue;
    }
    // Pone vector vacío
    this->drawings.emplace_back();
    // Se va al vector que se acaba de poner y se pone un data block
    drawings[this->dirCount].emplace_back(true, buffer);
    this->dirCount++;
  } 
  return 1;
}

int FileSystemLoader::readDrawings() {
  if (this->dirCount == 0) {
    cerr << "No hay directorios de los cuales guardar dibujos." << endl;
    return 0;
  }
  char filename[MAX_FILE_NAME];
  for (int i = 0; i < dirCount; ++i) {
    string completeFileName = "../aArt/Disk-01/" + (string)drawings[i][0].getName();

    cout<<"LEYENDO " << completeFileName << endl;

    FILE* drawingFile = fopen(completeFileName.c_str(), "r");

    if (!drawingFile) {
      cerr << "No se pudo abrir " << completeFileName << "." << endl;
      continue;
    }

    bool fileNotCompleted = true;
    int blocksPerDir = 0;
    while(fileNotCompleted) {
    
      int fileCompleted = 0;

      if(blocksPerDir == 0) {
        fileCompleted = this->drawings[i][0].saveDrawing(drawingFile);
      } else {
        Data dataBlock(false, "");
        fileCompleted = dataBlock.saveDrawing(drawingFile);
        this->drawings[i].push_back(dataBlock);
      }

      ++this->blockCount;
      ++blocksPerDir;
      
      if (fileCompleted == 1) {
        fileNotCompleted = false;
      }
    }
    this->updateBlocksLeft(drawings[i], blocksPerDir);
    fclose(drawingFile);
  }
  return 1;
}


void FileSystemLoader:: updateBlocksLeft(vector<Data>& data, int blocks) {
  for (int i = 0; i < data.size(); i++) {
    data[i].setBlocksLeft(--blocks);
  }
}


int FileSystemLoader::writeFileSystem() {
  FILE* file = fopen("filesystem.bin", "wb");
  if (!file) {
    cerr << "No se pudo abrir archivo para escritura binaria." << endl;
    return 0;
  }

  this->infoBlock->writeBin(file);
  this->infoBlock->print();

  for (int i = 0; i < drawings.size(); ++i) {
    for (int j = 0; j < drawings[i].size() ; ++j) {
      drawings[i][j].writeBin(file);
       drawings[i][j].print();
    }
  }

  fclose(file);
  return 1;
}


