/**
 * @file inputFuncs.c
 * @author Nathaniel Muesing
 * @date 20JAN2018
 * @brief File contains functions definition for file validation*/
#include "inputFuncs.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>


/** @brief Validate the file as a real actual thing.*/
FILE *
validateFile(char *fileName)
{
    FILE *src = NULL;
    struct stat fileInfo;
    src = fopen(fileName, "r");
    if(!src)
    {
        fprintf(stderr, "\nFailed to open file\n");
        return(NULL);
    }

    if(stat(fileName, &fileInfo) == -1)
    {
        fclose(src);
        fprintf(stderr, "\nNot a valid file\n");
        return(NULL);
    }

    return src;
}

