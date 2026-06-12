#include "Data.hpp"

Data::Data(bool firstBlock, char* filename) {
  memset(this->chars, '\0', sizeof(this->chars));
  memset(this->name, '\0', sizeof(this->name));
  memcpy(this->name, filename, MAX_FILE_NAME);
  if(firstBlock){
    this->firstBlock = '1';
  } else {
    this->firstBlock = '0';
  }

  this->blocksLeft = 0;
}

Data::~Data() {

}

/**
 * @brief Saves draing from a file in the buffer with a space of 252 bytes.
 * 
 * @param file File to read from.
 * @return int 1 if the buffer can keep all the characters from the drawing, 0
 * if there were more chaaracters left.
 */
int Data::saveDrawing(FILE* file) {
  char c;
   int charCounter = 0;
  
  // SI es el primer bloque, el espacio del nombre ya está ocupado.
  if (this->firstBlock == '1'){
    charCounter = MAX_FILE_NAME - 1;
    for (int i = 0; i < MAX_FILE_NAME; ++i) {
      this->chars[i] = this->name[i];
    }
  }
  
  while ((c = fgetc(file)) != EOF) {
    if (charCounter < MAX_DATA_CHARS) {
      this->chars[charCounter] = c;
    } else {
      break;
    }
    charCounter++;
  }
  
  if (c == EOF) {
    return 1;
  } else {
    return 0;
  }
}


void Data::setBlocksLeft(uint32_t blocksLeft) {
  this->blocksLeft = blocksLeft;
}

void Data::print() {
  for(int i = 0; i<MAX_DATA_CHARS;i++) {
    if(i == MAX_FILE_NAME) {
      cout << endl;
    }
    cout << this->chars[i];
    
  }
  cout << endl;
  cout << "Bloques que quedan de dibujo: " << this->blocksLeft << endl;
}

char* Data::getName() {
  return this->name;
}

void Data::writeBin(FILE* file) {
  // Escribe buffer de nombre, inclusive caracteres nulos
  fwrite(&this->firstBlock, sizeof(char), 1, file);

  // Escribe buffer de nombre, inclusive caracteres nulos
  fwrite(this->chars, sizeof(char), sizeof(this->chars), file);

  // Escribe número de bloque que contiene el resto de su figura (si existe)
  fwrite(&this->blocksLeft, sizeof(uint32_t), 1, file);
}