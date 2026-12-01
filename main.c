#include "lex.h"

int main()
{
    FILE *fp;

    fp = fopen("input.c", "r");

    if (fp == NULL)
    {
        printf("Error: Unable to open input file\n");
        return 1;
    }

    printf("----- LEXICAL ANALYSIS -----\n\n");

    analyze(fp);

    fclose(fp);

    return 0;
}