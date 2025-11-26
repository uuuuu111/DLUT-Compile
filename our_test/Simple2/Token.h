#ifndef TOKEN_H
#define TOKEN_H

#include <stdlib.h>
#include <string.h>

typedef struct Token
{
    int kind;
    char *image;
    struct Token *next;
    struct Token *specialToken;
    int beginLine, endLine;
    int beginColumn, endColumn;
} Token;

#endif /* TOKEN_H */