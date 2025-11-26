/* Simple2TokenManager.c */
#include "Simple2TokenManager.h"
#include "Simple2Constants.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-const-variable"

static const int jjnextStates[] = {0};

static const unsigned short jjstrLiteralChars_skip_space[] = {0x0020, 0};   /* space */
static const unsigned short jjstrLiteralChars_skip_tab[] = {0x0009, 0};     /* tab */
static const unsigned short jjstrLiteralChars_skip_newline[] = {0x000a, 0}; /* newline */
static const unsigned short jjstrLiteralChars_skip_cr[] = {0x000d, 0};      /* carriage return */
static const unsigned short jjstrLiteralChars_lbrace[] = {0x007b, 0};       /* { */
static const unsigned short jjstrLiteralChars_rbrace[] = {0x007d, 0};       /* } */

static const char *jjstrLiteralImages[] = {
    (const char *)jjstrLiteralChars_skip_space,
    (const char *)jjstrLiteralChars_skip_tab,
    (const char *)jjstrLiteralChars_skip_newline,
    (const char *)jjstrLiteralChars_skip_cr,
    (const char *)jjstrLiteralChars_lbrace,
    (const char *)jjstrLiteralChars_rbrace,
};

Token *Simple2TokenManager_FillToken(Simple2TokenManager *tm)
{
  if (!tm)
    return NULL;

  Token *t = (Token *)malloc(sizeof(Token));
  if (!t)
    return NULL;

  memset(t, 0, sizeof(Token));
  t->kind = tm->jjmatchedKind;

  if (tm->image && strlen(tm->image) > 0)
  {
    t->image = (char *)malloc(strlen(tm->image) + 1);
    if (t->image)
      strcpy(t->image, tm->image);
  }
  else
  {
    t->image = (char *)malloc(1);
    if (t->image)
      t->image[0] = '\0';
  }

  t->beginLine = tm->input_stream->beginLine;
  t->endLine = tm->input_stream->endLine;
  t->beginColumn = tm->input_stream->beginColumn;
  t->endColumn = tm->input_stream->endColumn;
  t->next = NULL;

  return t;
}

Token *Simple2TokenManager_GetNextToken(Simple2TokenManager *tm)
{
  if (!tm || !tm->input_stream)
    return NULL;

  while (1)
  {
    /* 检查是否到达文件末尾 */
    if (tm->input_stream->endOfInput)
    {
      tm->jjmatchedKind = 0;
      tm->jjmatchedPos = -1;

      Token *eofToken = (Token *)malloc(sizeof(Token));
      if (!eofToken)
        return NULL;
      memset(eofToken, 0, sizeof(Token));
      eofToken->kind = 0; /* EOF */
      eofToken->image = (char *)malloc(1);
      if (eofToken->image)
        eofToken->image[0] = '\0';
      eofToken->beginLine = tm->input_stream->endLine;
      eofToken->beginColumn = tm->input_stream->endColumn;
      eofToken->endLine = tm->input_stream->endLine;
      eofToken->endColumn = tm->input_stream->endColumn;
      return eofToken;
    }

    /* 读取当前字符 */
    tm->curChar = CharStream_ReadChar(tm->input_stream);

    /* 重置匹配状态 */
    tm->jjmatchedKind = 0;
    tm->jjmatchedPos = -1;
    memset(tm->image, 0, 256);

    /* 执行 DFA 状态机进行词法分析 */
    Simple2TokenManager_jjMoveStringLiteralDfa0_0(tm);

    /* 处理 SKIP tokens */
    if (tm->jjmatchedKind == SKIP_SPACE ||
        tm->jjmatchedKind == SKIP_TAB ||
        tm->jjmatchedKind == SKIP_NEWLINE ||
        tm->jjmatchedKind == SKIP_CR)
    {
      /* 跳过这个 token，继续下一个 */
      continue;
    }

    /* 如果匹配到有效 token，返回它 */
    if (tm->jjmatchedKind != 0 && tm->jjmatchedKind != 0x7fffffff)
    {
      /* 构造 token 的 image */
      char charBuf[2];
      charBuf[0] = tm->curChar;
      charBuf[1] = '\0';
      strcpy(tm->image, charBuf);

      return Simple2TokenManager_FillToken(tm);
    }

    /* 如果没有匹配到任何东西，报错 */
    fprintf(stderr, "Unexpected character: '%c' (ASCII %d) at line %d, column %d\n",
            (tm->curChar >= 32 && tm->curChar < 127) ? tm->curChar : '?',
            (int)(unsigned char)tm->curChar,
            tm->input_stream->endLine, tm->input_stream->endColumn);
  }
}

/* Lexer state names */
const char *lexStateNames[] = {"DEFAULT"};

Simple2TokenManager *Simple2TokenManager_New(CharStream *stream)
{
  if (!stream)
    return NULL;

  Simple2TokenManager *tm = (Simple2TokenManager *)malloc(sizeof(Simple2TokenManager));
  if (!tm)
    return NULL;

  memset(tm, 0, sizeof(Simple2TokenManager));
  tm->input_stream = stream;
  tm->debugStream = stderr;
  tm->curLexState = 0;
  tm->image = (char *)malloc(256);
  if (!tm->image)
  {
    free(tm);
    return NULL;
  }
  tm->jjimageLen = 0;
  return tm;
}

void Simple2TokenManager_Delete(Simple2TokenManager *tm)
{
  if (!tm)
    return;
  if (tm->image)
    free(tm->image);
  free(tm);
}

int Simple2TokenManager_jjStopAtPos(Simple2TokenManager *tm, int pos, int kind)
{
  tm->jjmatchedKind = kind;
  tm->jjmatchedPos = pos;
  return pos + 1;
}

int Simple2TokenManager_jjMoveStringLiteralDfa0_0(Simple2TokenManager *tm)
{
  if (!tm)
    return 1;

  switch (tm->curChar)
  {
  case ' ': /* space */
    return Simple2TokenManager_jjStopAtPos(tm, 0, SKIP_SPACE);
  case '\t': /* tab */
    return Simple2TokenManager_jjStopAtPos(tm, 0, SKIP_TAB);
  case '\n': /* newline */
    return Simple2TokenManager_jjStopAtPos(tm, 0, SKIP_NEWLINE);
  case '\r': /* carriage return */
    return Simple2TokenManager_jjStopAtPos(tm, 0, SKIP_CR);
  case '{': /* left brace */
    return Simple2TokenManager_jjStopAtPos(tm, 0, LBRACE);
  case '}': /* right brace */
    return Simple2TokenManager_jjStopAtPos(tm, 0, RBRACE);
  default:
    return 1;
  }
}

/** Token literal values. */