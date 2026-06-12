#include "nachostable.h"
#include "system.h"
#include "unistd.h"

#define MAX_OPEN_FILES 128  // This value can be adjusted

NachosOpenFilesTable::NachosOpenFilesTable() {
    openFiles = new int[MAX_OPEN_FILES];
    openFilesMap = new BitMap(MAX_OPEN_FILES);
    usage = 0;
    // Mark the first three spaces in the openFilesMap since they are being used
    // by the ConsoleInput, ConsoleOutput and ConsoleError.
    openFilesMap->Mark(0);
    openFilesMap->Mark(1);
    openFilesMap->Mark(2);
}

NachosOpenFilesTable::~NachosOpenFilesTable() {
    for (int i = 0; i < MAX_OPEN_FILES; i++) {
        if (openFilesMap->Test(i)) {
            Close(i);
        }
    }
    delete[] openFiles;
    delete openFilesMap;
}

int NachosOpenFilesTable::Open(int unixHandle) {
    int index = openFilesMap->Find();  // Finds free index
    if (index == -1) {
        return -1;        // Full table
    }
    openFiles[index] = unixHandle;
    return index;
}

int NachosOpenFilesTable::Close(int nachosHandle) {
    if (!openFilesMap->Test(nachosHandle)) {
        return -1;
    }
    int unixHandle = openFiles[nachosHandle];
    close(unixHandle);
    openFilesMap->Clear(nachosHandle);
    return 0;
}

bool NachosOpenFilesTable::isOpened(int nachosHandle) {
    return openFilesMap->Test(nachosHandle);
}

int NachosOpenFilesTable::getUnixHandle(int nachosHandle) {
    if (!isOpened(nachosHandle)) {
        return -1;
    }
    return openFiles[nachosHandle];
}

void NachosOpenFilesTable::addThread() {
    usage++;
}

void NachosOpenFilesTable::delThread() {
    usage--;
    if (usage == 0) {
        delete this;
    }
}

void NachosOpenFilesTable::Print() {
    printf("Tabla de archivos abiertos:\n");
    for (int i = 0; i < MAX_OPEN_FILES; i++) {
        if (openFilesMap->Test(i)) {
            printf(" [%d] → UnixHandle %d\n", i, openFiles[i]);
        }
    }
}
