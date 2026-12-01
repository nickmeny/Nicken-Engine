#ifndef ERROR_H
#define ERROR_H

typedef enum
{
    ERR_OK=0,
    ERR_FILE_NOT_FOUND,
    ERR_CANT_CREATE_DIR,
    ERR_FIELD_NOT_FOUND,
    ERR_OUT_OF_MEM,
    ERR_NUMBER_NOT_INT,
    ERR_NUMBER_NOT_CHAR,
    ERR_NUMBER_NOT_STRING,
    ERR_NUMBER_NOT_DOUBLE,
    ERR_NUMBER_NOT_FLOAT,
    ERR_POINTER_NULL,
}ErrorType;

extern ErrorType g_last_error;
void error_set(ErrorType err);
ErrorType error_get(void);
const char* error_string(ErrorType err);
#endif