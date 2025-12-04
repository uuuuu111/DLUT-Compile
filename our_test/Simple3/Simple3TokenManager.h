#ifndef SIMPLE3TOKENMANAGER_H
#define SIMPLE3TOKENMANAGER_H

#include "Token.h"
#include "CharStream.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct ErrorHandler {
  int errorCount;
  FILE *debugStream;
  char *message;
} ErrorHandler;

typedef struct Simple3TokenManager {
  CharStream *input_stream;
  FILE *debugStream;
  int curLexState;
  int jjnewStateCnt;
  int jjround;
  int jjmatchedPos;
  int jjmatchedKind;
  int curChar;
  char *image;
  int jjimageLen;
  int lengthOfMatch;
  Token *tokenBeingMatched;
  ErrorHandler *errorHandler;
} Simple3TokenManager;

Simple3TokenManager* Simple3TokenManager_New(CharStream *stream);
void Simple3TokenManager_Delete(Simple3TokenManager *tm);
Token* Simple3TokenManager_GetNextToken(Simple3TokenManager *tm);
void Simple3TokenManager_SetDebugStream(Simple3TokenManager *tm, FILE *ds);

#endif
