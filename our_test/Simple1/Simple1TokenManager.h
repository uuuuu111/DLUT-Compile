#ifndef SIMPLE1TOKEN_MANAGER_H
#define SIMPLE1TOKEN_MANAGER_H

#include "Token.h"
#include "CharStream.h"

typedef struct Simple1TokenManager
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
} Simple1TokenManager;

/* TokenManager 函数声明 */
Simple1TokenManager *Simple1TokenManager_New(CharStream *stream);
void Simple1TokenManager_Delete(Simple1TokenManager *tm);
Token *Simple1TokenManager_FillToken(Simple1TokenManager *tm);
Token *Simple1TokenManager_GetNextToken(Simple1TokenManager *tm);
int Simple1TokenManager_jjStopAtPos(Simple1TokenManager *tm, int pos, int kind);
int Simple1TokenManager_jjMoveStringLiteralDfa0_0(Simple1TokenManager *tm);

#endif /* SIMPLE1TOKEN_MANAGER_H */