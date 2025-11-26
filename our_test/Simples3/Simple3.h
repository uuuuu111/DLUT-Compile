#ifndef SIMPLE3_H
#define SIMPLE3_H

#include "Token.h"
#include "Simple3TokenManager.h"

typedef struct
{
    Simple3TokenManager *tokenManager;
    Token *currentToken;
    int errorCount;
    int nestingLevel;
} Simple3Parser;

#endif /* SIMPLE3_H */