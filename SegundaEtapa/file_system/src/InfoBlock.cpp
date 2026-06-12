#include "InfoBlock.hpp"

InfoBlock::InfoBlock(char* name) {
  memset(this->name, '\0', sizeof(this->name));  // Primero inicializamos caracteres a nulos.
  strncpy(this->name, name, sizeof(this->name));
  this->blockAmount  = 0;
  this->dirAmount = 0;
  this->firstDirBlock = 0;
  this->firstDataBlock = 0;
}

InfoBlock::InfoBlock() {
  memset(this->name, '\0', sizeof(this->name));  // Primero inicializamos caracteres a nulos.
}

InfoBlock::~InfoBlock() {

}

uint32_t InfoBlock::getBlockAmount() {
  return this->blockAmount;
}

char* InfoBlock::getName() {
  return this->name;
}

uint32_t InfoBlock::getFirstDirBlock() {
  return this->firstDirBlock;
}

uint32_t InfoBlock::getFirstDataBlock() {
  return firstDataBlock;
}

void InfoBlock::updateInfoBlock(uint32_t blockAmount, uint32_t firstDirBlock,
    uint32_t firstDataBlock, uint32_t dirAmount) {
  this->blockAmount = blockAmount;
  this->firstDirBlock = firstDirBlock;
  this->firstDataBlock = firstDataBlock;
  this->dirAmount = dirAmount;
}

void InfoBlock::writeBin(FILE* file) {
  // Escribe buffer de nombre, inclusive caracteres nulos
  fwrite(this->name, sizeof(char), sizeof(this->name), file);

  // Escribe cantidad total de bloques
  fwrite(&this->blockAmount, sizeof(uint32_t), 1, file);

  // Escribe cantidad total de directorios
  fwrite(&this->dirAmount, sizeof(uint32_t), 1, file);

  // Escribe primer bloque de directorio
  fwrite(&this->firstDirBlock, sizeof(uint32_t), 1, file);

  // Escribe primer bloque de datos
  fwrite(&this->firstDataBlock, sizeof(uint32_t), 1, file);
}

void InfoBlock::readBin(FILE* file) {
  // Lee buffer de nombre, inclusive caracteres nulos
  fread(this->name, sizeof(char), sizeof(this->name), file);

  // Lee cantidad total de bloques
  fread(&this->blockAmount, sizeof(uint32_t), 1, file);

  // Lee cantidad total de directorios
  fread(&this->dirAmount, sizeof(uint32_t), 1, file);

  // Lee primer bloque de directorio
  fread(&this->firstDirBlock, sizeof(uint32_t), 1, file);

  // Lee primer bloque de datos
  fread(&this->firstDataBlock, sizeof(uint32_t), 1, file);
}

void InfoBlock::print() {
  cout << "INFOBLOCK:" << endl;
  cout << "Nombre: " << this->name << endl;
  cout << "Cantidad de archivos: " << this->dirAmount << endl;
  cout << "Bloques totales: " << this->blockAmount << endl;
  cout << "Primer bloque de directorio: " << this->firstDirBlock << endl;
  cout << "Primer bloque de datos: " << this->firstDataBlock << endl;
}