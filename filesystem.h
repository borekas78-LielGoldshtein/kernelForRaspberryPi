#pragma once

//The RAM filesystem holds up to 16 files with 31-byte names and 255-byte contents
//Initialization clears all files and restarting the kernel loses their contents
void initFilesystem();
bool createFile(const char* name);
//Replace contents only when the file exists and the complete text fits
bool writeFile(const char* name, const char* contents);
//The returned pointer is valid until the file is modified, deleted or reset
const char* readFile(const char* name);
bool deleteFile(const char* name);
//Visit each file name and return the number of files, or -1 for a null visitor
int listFiles(void (*visit)(const char* name));
