#include "error_handle.h"

/*
This is a first try to do sth with error handle. I cant understand how to make the error handling in te engine and specifficl in C. Pls, dear contributors, right a better code fot
error handling and add some comments to read it and learn from it. I have no idead and I didnd find anythink in the web for that. If you have any idea added to the next realese!! 
*/

ErrorType g_last_error = ERR_OK;

void error_set(ErrorType err)
{
    g_last_error = err;
}

ErrorType error_get(void)
{
    return g_last_error;
}

void error_clear(void)
{
    g_last_error = ERR_OK;
}

const char* error_string(ErrorType err)
{
    switch(err)
    {
        case ERR_OK:                 return "No Error";
        case ERR_FILE_NOT_FOUND:     return "[ERROR] File not found";
        case ERR_FIELD_NOT_FOUND:    return "[ERROR] Field not found";
        case ERR_NUMBER_NOT_INT:     return "[ERROR] Number is not an integer";
        case ERR_NUMBER_NOT_CHAR:    return "[ERROR] Value is not a char";
        case ERR_NUMBER_NOT_DOUBLE:  return "[ERROR] Number is not a double";
        case ERR_NUMBER_NOT_FLOAT:   return "[ERROR] Number is not a float";    
        case ERR_NUMBER_NOT_STRING:  return "[ERROR] Value is not a string";    
        case ERR_POINTER_NULL:       return "[ERROR] Pointer has a null value";
        case ERR_CANT_CREATE_DIR:    return "[ERROR] Can't create Dir. Check permisions";
        default:                     return "[ERROR] Unknown Error";
    }
}