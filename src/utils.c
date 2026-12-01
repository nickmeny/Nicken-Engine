#include <stdio.h>
#include "error_handle.h"
#include <stdlib.h>
#include <string.h>
#include "raylib.h"
long FileSize(FILE * file)
{
    fseek(file,0,SEEK_END);
    long l = ftell(file);
    fseek(file,0,SEEK_SET);
    return l;
}

const char * GetFullFileName(const char * dir,const char * filename)
{
    size_t len = strlen(dir) + strlen(filename) + 2;
    char * new_filename = malloc(sizeof(char)*len);
    if(!new_filename)
    {
        error_set(ERR_OUT_OF_MEM);
        return NULL;
    }
    snprintf(new_filename,len,"%s/%s",dir,filename);
    return new_filename;
}

const char * GetFileFromExtesion(const char * dir,const char* file_extesion)
{
    // const char * FolderPath = GetConfigsFolder();
    // printf("%s\n",GetConfigsFolder());
    if(!dir)
    {
        error_set(ERR_OUT_OF_MEM);
        return NULL;
    }
    FilePathList files = LoadDirectoryFilesEx(dir,file_extesion,false);
    const char * foundFile = NULL;
    if(files.count>0)
    {
        foundFile = files.paths[0];
    }
    const char * copy_path = NULL;
    if(foundFile!=NULL)
    {
        copy_path = strdup(foundFile);
    }
    UnloadDirectoryFiles(files);
    return copy_path;
}

const char * GetFolderPath(const char * folderName)
{
    
    const char * application_path = GetApplicationDirectory();
    size_t len = strlen(folderName) + strlen(application_path) + 1;
    const char * path = malloc(len);
    snprintf((char*)path,len,"%s%s/",application_path,folderName);
    return path;

}

void FreePathOrFile(const char * path_file)
{
    if(path_file){
        free((void*)path_file);
    }
}