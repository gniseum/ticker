/**
 * @file ticker .c
 * @author Nathaniel Muesing
 * @date 20JAN2018
 * @brief File contains main function for ticker program. 
 * Supporting files are bst.c, bst.h, inputFuncs.h and
 * inputFuncs.c. Will create a bst containing stock share 
 * price, stock ticker symbol, and company name if entered.*/
#define  _GNU_SOURCE 

#include "inputFuncs.h"
#include "bst.h"
#include "bst.c"
#include <stdio.h>
#include <stdlib.h>


int main(int argc, char **argv)
{
    bst *bst = bst_Create();
    char *line = NULL;
    size_t len = 0;
    int read = 0;
    char tickSymbol[6];
    double value = 0;
    char company[1024];
    if(argc >= 2)
    {
        FILE *fileP = validateFile(argv[1]);
        if(fileP)
        {
            /** Following will read from valid file if in argv[1]*/
            while((read = getline(&line, &len, fileP)) != -1)
            {
                int assigned = 0;
                assigned = sscanf(line, "%5s %lf %[ a-zA-Z^\n]",
                        tickSymbol, &value, company);
                if(assigned == 3)
                {
                    bst_Add(bst, value, tickSymbol, company);
                }
                else if(assigned == 2)
                {
                    bst_Add(bst, value, tickSymbol, NULL);
                }
                else
                {
                    fprintf(stderr, "\nInvalid entry.\nUsage:"
                            "TICKR 1.00 Company Name\nShare price"
                            "must be in 1.00 - 1000000\n");
                }
            }
            fclose(fileP);
            free(line);
        }
    }
    len = 0;
    /** Following will read from stdin*/
    while((read = getline(&line, &len, stdin)) != -1)
    {
        int assigned = 0;
        assigned = sscanf(line, "%5s %lf %s[^\n]",
                tickSymbol, &value, company);
        if(assigned == 3)
        {
            bst_Add(bst, value, tickSymbol, company);
        }
        else if(assigned == 2)
        {
            bst_Add(bst, value, tickSymbol, NULL);
        }
    }
    bst_print(bst);
    puts("");
    if(line)
    {
        free(line);
    }

    bst_Disassemble(bst);
}
