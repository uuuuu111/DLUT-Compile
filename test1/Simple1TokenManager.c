/* Simple1TokenManager.c */
#include "Simple1TokenManager.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

Simple1TokenManager* Simple1TokenManager_New(CharStream *stream) {
  Simple1TokenManager *tm = (Simple1TokenManager*)malloc(sizeof(Simple1TokenManager));
  if (!tm) return NULL;
  
  memset(tm, 0, sizeof(Simple1TokenManager));
  tm->input_stream = stream;
  tm->debugStream = stderr;
  tm->curLexState = 0;
  tm->jjround = 0;
  tm->jjmatchedPos = -1;
  tm->jjmatchedKind = 0x7fffffff;
  tm->curChar = 0;
  tm->image = (char*)malloc(1024);
  if (!tm->image) {
    free(tm);
    return NULL;
  }
  tm->jjimageLen = 0;
  tm->lengthOfMatch = 0;
  
  tm->errorHandler = (ErrorHandler*)malloc(sizeof(ErrorHandler));
  if (!tm->errorHandler) {
    free(tm->image);
    free(tm);
    return NULL;
  }
  tm->errorHandler->errorCount = 0;
  tm->errorHandler->debugStream = stderr;
  
  return tm;
}

void Simple1TokenManager_Delete(Simple1TokenManager *tm) {
  if (!tm) return;
  if (tm->image) free(tm->image);
  if (tm->tokenBeingMatched) Token_Delete(tm->tokenBeingMatched);
  if (tm->errorHandler) free(tm->errorHandler);
  free(tm);
}

void Simple1TokenManager_SetDebugStream(Simple1TokenManager *tm, FILE *ds) {
  if (tm) {
    tm->debugStream = ds;
    if (tm->errorHandler) tm->errorHandler->debugStream = ds;
  }
}

/* ✅ 获取下一个 token - 修复无限循环问题 */
Token* Simple1TokenManager_GetNextToken(Simple1TokenManager *tm) {
  Token *matchedToken = NULL;
  int c;
  
  if (!tm || !tm->input_stream) {
    fprintf(tm ? tm->debugStream : stderr, "ERROR: TokenManager or input_stream is NULL\n");
    return NULL;
  }
  
  /* ✅ 外层循环：跳过不关心的字符（空格、制表符） */
  while (1) {
    /* 检查输入结束 */
    if (CharStream_EndOfInput(tm->input_stream)) {
      fprintf(stderr, "[TokenMgr] EOF reached\n");
      matchedToken = Token_New(0, "EOF");
      if (matchedToken) {
        matchedToken->kind = 0;
        matchedToken->beginLine = tm->input_stream->beginLine;
        matchedToken->endLine = tm->input_stream->endLine;
        matchedToken->beginColumn = tm->input_stream->beginColumn;
        matchedToken->endColumn = tm->input_stream->endColumn;
        fprintf(stderr, "[TokenMgr] Created EOF token with kind=%d\n", matchedToken->kind);
      }
      return matchedToken;
    }
    
    /* 重置缓冲并读取下一个字符 */
    CharStream_ResetBuffer(tm->input_stream);
    tm->curChar = CharStream_BeginToken(tm->input_stream);
    fprintf(stderr, "[TokenMgr] Read char: '%c' (ASCII %d)\n", 
            isprint(tm->curChar) ? tm->curChar : '?', tm->curChar);
    
    tm->jjmatchedKind = 0x7fffffff;
    tm->jjmatchedPos = -1;
    
    /* ✅ 内层 switch：处理每个字符 */
    switch (tm->curChar) {
      case '\n':  /* Token kind 1 */
        fprintf(stderr, "[TokenMgr] Creating NEWLINE token (kind=1)\n");
        tm->jjmatchedKind = 1;
        matchedToken = Token_New(1, "\\n");
        break;
      
      case '\r':  /* Token kind 2 */
        fprintf(stderr, "[TokenMgr] Creating CR token (kind=2)\n");
        tm->jjmatchedKind = 2;
        matchedToken = Token_New(2, "\\r");
        break;
      
      case '{':   /* Token kind 3 */
        fprintf(stderr, "[TokenMgr] Creating LBRACE token (kind=3)\n");
        tm->jjmatchedKind = 3;
        matchedToken = Token_New(3, "{");
        break;
      
      case '}':   /* Token kind 4 */
        fprintf(stderr, "[TokenMgr] Creating RBRACE token (kind=4)\n");
        tm->jjmatchedKind = 4;
        matchedToken = Token_New(4, "}");
        break;
      
      case ' ':   /* 跳过空格 */
      case '\t':  /* 跳过制表符 */
        fprintf(stderr, "[TokenMgr] Skipping whitespace\n");
        continue;  /* ✅ 继续外层循环 */
      
      default:
        if (!isspace(tm->curChar)) {
          fprintf(stderr, "[TokenMgr] Skipping unexpected character '%c'\n", 
                  isprint(tm->curChar) ? tm->curChar : '?');
        }
        continue;  /* ✅ 继续外层循环 */
    }
    
    /* 返回匹配的 token */
    if (tm->jjmatchedKind != 0x7fffffff && matchedToken) {
      matchedToken->beginLine = tm->input_stream->beginLine;
      matchedToken->endLine = tm->input_stream->endLine;
      matchedToken->beginColumn = tm->input_stream->beginColumn;
      matchedToken->endColumn = tm->input_stream->endColumn;
      fprintf(stderr, "[TokenMgr] Returning token with kind=%d, image='%s'\n", 
              matchedToken->kind, matchedToken->image ? matchedToken->image : "");
      return matchedToken;
    }
  }
  
  return NULL;
}
