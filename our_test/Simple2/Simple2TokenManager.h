#ifndef SIMPLE2_TOKEN_MANAGER_H
#define SIMPLE2_TOKEN_MANAGER_H

#include <stdio.h>
#include <stdlib.h>
#include "Token.h"
#include "CharStream.h"

/* Simple2TokenManager 结构体定义 */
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
} Simple2TokenManager;

/* TokenManager 函数声明 */
Simple2TokenManager *Simple2TokenManager_New(CharStream *stream);
void Simple2TokenManager_Delete(Simple2TokenManager *tm);
Token *Simple2TokenManager_FillToken(Simple2TokenManager *tm);
Token *Simple2TokenManager_GetNextToken(Simple2TokenManager *tm);
int Simple2TokenManager_jjStopAtPos(Simple2TokenManager *tm, int pos, int kind);
int Simple2TokenManager_jjMoveStringLiteralDfa0_0(Simple2TokenManager *tm);

#endif /* SIMPLE2_TOKEN_MANAGER_H */