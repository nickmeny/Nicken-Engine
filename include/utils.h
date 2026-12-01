#pragma once
#include <stdio.h>
//Return the size of a file 
long FileSize(const FILE * file);
/*
All the following functions return a string in the heap. CALLER MUST FREE THEM CURRECTLY
*/
//Returns a full path for the file. It combines the dir and the filename
const char * GetFullFileName(const char * dir,const char * filename);
//Gets the first file from the dir with the specific file_extesion and returns the path for the file 
const char * GetFileFromExtesion(const char * dir,const char* file_extesion);
//Get the full folder path
const char * GetFolderPath(const char * folderName);
//Free the const char* so not to have to cast;
void FreePathOrFile(const char * path_file);