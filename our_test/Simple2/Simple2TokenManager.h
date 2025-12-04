#ifndef SIMPLE2TOKENMANAGER_H
#define SIMPLE2TOKENMANAGER_H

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

typedef struct Simple2TokenManager {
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
} Simple2TokenManager;

Simple2TokenManager* Simple2TokenManager_New(CharStream *stream);
void Simple2TokenManager_Delete(Simple2TokenManager *tm);
Token* Simple2TokenManager_GetNextToken(Simple2TokenManager *tm);
void Simple2TokenManager_SetDebugStream(Simple2TokenManager *tm, FILE *ds);

#endif
