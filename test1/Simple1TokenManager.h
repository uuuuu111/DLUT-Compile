#ifndef SIMPLE1TOKENMANAGER_H
#define SIMPLE1TOKENMANAGER_H

#include "Token.h"
#include "CharStream.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* ✅ 错误处理器 */
typedef struct ErrorHandler {
  int errorCount;
  FILE *debugStream;
  char *message;
} ErrorHandler;

/* ✅ TokenManager 结构体 */
typedef struct Simple1TokenManager {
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
} Simple1TokenManager;

Simple1TokenManager* Simple1TokenManager_New(CharStream *stream);
void Simple1TokenManager_Delete(Simple1TokenManager *tm);
Token* Simple1TokenManager_GetNextToken(Simple1TokenManager *tm);
void Simple1TokenManager_SetDebugStream(Simple1TokenManager *tm, FILE *ds);

#endif
