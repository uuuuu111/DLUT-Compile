#ifndef SIMPLE3_TOKEN_MANAGER_H
#define SIMPLE3_TOKEN_MANAGER_H

#include <stdio.h>
#include <stdlib.h>
#include "Token.h"
#include "CharStream.h"

/* Simple3TokenManager 结构体定义 */
typedef struct
{
    CharStream *input_stream;
    FILE *debugStream;
    int curLexState;
    int jjnewStateCnt;
    int jjround;
    int jjmatchedPos;
    int jjmatchedKind;
    char curChar;
    char *image;
    int jjimageLen;
    int lengthOfMatch;
} Simple3TokenManager;

/* TokenManager 函数声明 */
Simple3TokenManager *Simple3TokenManager_New(CharStream *stream);
void Simple3TokenManager_Delete(Simple3TokenManager *tm);
Token *Simple3TokenManager_FillToken(Simple3TokenManager *tm);
Token *Simple3TokenManager_GetNextToken(Simple3TokenManager *tm);
int Simple3TokenManager_jjStopAtPos(Simple3TokenManager *tm, int pos, int kind);
int Simple3TokenManager_jjMoveStringLiteralDfa0_0(Simple3TokenManager *tm);

#endif /* SIMPLE3_TOKEN_MANAGER_H */