/* Simple1TokenManager.c */
#include "Simple1TokenManager.h"
#include "Simple1Constants.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int jjnextStates[] = {0};
static const unsigned short jjstrLiteralChars_0[] = {0};

static const unsigned short jjstrLiteralChars_1[] = {0x000a, 0};
static const unsigned short jjstrLiteralChars_2[] = {0x000d, 0};

static const unsigned short jjstrLiteralChars_3[] = {0x007b, 0};
static const unsigned short jjstrLiteralChars_4[] = {0x007d, 0};
static const char *jjstrLiteralImages[] = {
    (const char *)jjstrLiteralChars_0,
    (const char *)jjstrLiteralChars_1,
    (const char *)jjstrLiteralChars_2,
    (const char *)jjstrLiteralChars_3,
    (const char *)jjstrLiteralChars_4,
};

Token *Simple1TokenManager_FillToken(Simple1TokenManager *tm)
{
  Token *t = (Token *)malloc(sizeof(Token));
  if (!t)
    return NULL;
  memset(t, 0, sizeof(Token));
  t->kind = tm->jjmatchedKind;
  t->image = (char *)malloc(strlen(tm->image) + 1);
  if (t->image)
    strcpy(t->image, tm->image);
  t->beginLine = tm->input_stream->beginLine;
  t->endLine = tm->input_stream->endLine;
  t->beginColumn = tm->input_stream->beginColumn;
  t->endColumn = tm->input_stream->endColumn;
  t->next = NULL;
  return t;
}

Token *Simple1TokenManager_GetNextToken(Simple1TokenManager *tm)
{
  while (1)
  {
    /* 检查是否到达文件末尾 */
    if (tm->input_stream->endOfInput)
    {
      tm->jjmatchedKind = 0;
      tm->jjmatchedPos = -1;
      /* 返回 EOF token */
      Token *eofToken = (Token *)malloc(sizeof(Token));
      if (!eofToken)
        return NULL;
      memset(eofToken, 0, sizeof(Token));
      eofToken->kind = 0; /* EOF token kind */
      eofToken->image = (char *)malloc(1);
      if (eofToken->image)
        eofToken->image[0] = '\0';
      eofToken->beginLine = tm->input_stream->endLine;
      eofToken->beginColumn = tm->input_stream->endColumn;
      eofToken->endLine = tm->input_stream->endLine;
      eofToken->endColumn = tm->input_stream->endColumn;
      return eofToken;
    }

    /* 开始新 token 的读取 */
    tm->curChar = CharStream_ReadChar(tm->input_stream);

    /* 重置匹配状态 */
    tm->jjmatchedKind = 0;
    tm->jjmatchedPos = -1;
    tm->jjimageLen = 0;
    memset(tm->image, 0, 256);

    /* 执行 DFA 状态机进行词法分析 */
    Simple1TokenManager_jjMoveStringLiteralDfa0_0(tm);

    /* 如果匹配到 token，返回它 */
    if (tm->jjmatchedKind != 0)
    {
      /* 构造 token 的 image */
      char charBuf[2];
      charBuf[0] = tm->curChar;
      charBuf[1] = '\0';
      strcpy(tm->image, charBuf);

      return Simple1TokenManager_FillToken(tm);
    }

    /* 如果没有匹配，跳过这个字符，继续下一个 */
  }
}

/* Lexer state names */
const char *lexStateNames[] = {"DEFAULT"};

Simple1TokenManager *Simple1TokenManager_New(CharStream *stream)
{
  Simple1TokenManager *tm = (Simple1TokenManager *)malloc(sizeof(Simple1TokenManager));
  if (!tm)
    return NULL;
  memset(tm, 0, sizeof(Simple1TokenManager));
  tm->input_stream = stream;
  tm->debugStream = stderr;
  tm->curLexState = 0;
  tm->image = (char *)malloc(256);
  if (!tm->image)
  {
    free(tm);
    return NULL;
  }
  return tm;
}

void Simple1TokenManager_Delete(Simple1TokenManager *tm)
{
  if (!tm)
    return;
  if (tm->image)
    free(tm->image);
  free(tm);
}

int Simple1TokenManager_jjStopAtPos(Simple1TokenManager *tm, int pos, int kind)
{
  tm->jjmatchedKind = kind;
  tm->jjmatchedPos = pos;
  return pos + 1;
}

int Simple1TokenManager_jjMoveStringLiteralDfa0_0(Simple1TokenManager *tm)
{
  switch (tm->curChar)
  {
  case 10:
    return Simple1TokenManager_jjStopAtPos(tm, 0, 1);
  case 13:
    return Simple1TokenManager_jjStopAtPos(tm, 0, 2);
  case 123:
    return Simple1TokenManager_jjStopAtPos(tm, 0, 3);
  case 125:
    return Simple1TokenManager_jjStopAtPos(tm, 0, 4);
  default:
    return 1;
  }
}

/** Token literal values. */