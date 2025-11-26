/* Simple3TokenManager.c */
#include "Simple3TokenManager.h"
#include "Simple3Constants.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-const-variable"

static const int jjnextStates[] = {0};

static const unsigned short jjstrLiteralChars_skip_space[] = {0x0020, 0};
static const unsigned short jjstrLiteralChars_skip_tab[] = {0x0009, 0};
static const unsigned short jjstrLiteralChars_skip_newline[] = {0x000a, 0};
static const unsigned short jjstrLiteralChars_skip_cr[] = {0x000d, 0};
static const unsigned short jjstrLiteralChars_lbrace[] = {0x007b, 0};
static const unsigned short jjstrLiteralChars_rbrace[] = {0x007d, 0};

static const char *jjstrLiteralImages[] = {
    (const char *)jjstrLiteralChars_skip_space,
    (const char *)jjstrLiteralChars_skip_tab,
    (const char *)jjstrLiteralChars_skip_newline,
    (const char *)jjstrLiteralChars_skip_cr,
    (const char *)jjstrLiteralChars_lbrace,
    (const char *)jjstrLiteralChars_rbrace,
};

Token *Simple3TokenManager_FillToken(Simple3TokenManager *tm)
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

Token *Simple3TokenManager_GetNextToken(Simple3TokenManager *tm)
{
  if (!tm || !tm->input_stream)
    return NULL;

  while (1)
  {
    if (tm->input_stream->endOfInput)
    {
      tm->jjmatchedKind = 0;
      tm->jjmatchedPos = -1;

      Token *eofToken = (Token *)malloc(sizeof(Token));
      if (!eofToken)
        return NULL;
      memset(eofToken, 0, sizeof(Token));
      eofToken->kind = 0;
      eofToken->image = (char *)malloc(1);
      if (eofToken->image)
        eofToken->image[0] = '\0';
      eofToken->beginLine = tm->input_stream->endLine;
      eofToken->beginColumn = tm->input_stream->endColumn;
      eofToken->endLine = tm->input_stream->endLine;
      eofToken->endColumn = tm->input_stream->endColumn;
      return eofToken;
    }

    tm->curChar = CharStream_ReadChar(tm->input_stream);

    tm->jjmatchedKind = 0;
    tm->jjmatchedPos = -1;
    memset(tm->image, 0, 256);

    Simple3TokenManager_jjMoveStringLiteralDfa0_0(tm);

    if (tm->jjmatchedKind == SKIP_SPACE ||
        tm->jjmatchedKind == SKIP_TAB ||
        tm->jjmatchedKind == SKIP_NEWLINE ||
        tm->jjmatchedKind == SKIP_CR)
    {
      continue;
    }

    if (tm->jjmatchedKind != 0 && tm->jjmatchedKind != 0x7fffffff)
    {
      char charBuf[2];
      charBuf[0] = tm->curChar;
      charBuf[1] = '\0';
      strcpy(tm->image, charBuf);

      return Simple3TokenManager_FillToken(tm);
    }

    fprintf(stderr, "Unexpected character: '%c' (ASCII %d) at line %d, column %d\n",
            (tm->curChar >= 32 && tm->curChar < 127) ? tm->curChar : '?',
            (int)(unsigned char)tm->curChar,
            tm->input_stream->endLine, tm->input_stream->endColumn);
  }
}

const char *lexStateNames[] = {"DEFAULT"};

/* 注意：不要在这里重复定义 Simple3TokenManager 结构体 */
/* 它已经在 Simple3TokenManager.h 中定义了 */

Simple3TokenManager *Simple3TokenManager_New(CharStream *stream)
{
  if (!stream)
    return NULL;

  Simple3TokenManager *tm = (Simple3TokenManager *)malloc(sizeof(Simple3TokenManager));
  if (!tm)
    return NULL;

  memset(tm, 0, sizeof(Simple3TokenManager));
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

void Simple3TokenManager_Delete(Simple3TokenManager *tm)
{
  if (!tm)
    return;
  if (tm->image)
    free(tm->image);
  free(tm);
}

/* 注意：函数签名必须与头文件匹配 */
int Simple3TokenManager_jjStopAtPos(Simple3TokenManager *tm, int pos, int kind)
{
  if (!tm)
    return 1;
  tm->jjmatchedKind = kind;
  tm->jjmatchedPos = pos;
  return pos + 1;
}

int Simple3TokenManager_jjMoveStringLiteralDfa0_0(Simple3TokenManager *tm)
{
  if (!tm)
    return 1;

  switch (tm->curChar)
  {
  case ' ':
    return Simple3TokenManager_jjStopAtPos(tm, 0, SKIP_SPACE);
  case '\t':
    return Simple3TokenManager_jjStopAtPos(tm, 0, SKIP_TAB);
  case '\n':
    return Simple3TokenManager_jjStopAtPos(tm, 0, SKIP_NEWLINE);
  case '\r':
    return Simple3TokenManager_jjStopAtPos(tm, 0, SKIP_CR);
  case '{':
    return Simple3TokenManager_jjStopAtPos(tm, 0, LBRACE);
  case '}':
    return Simple3TokenManager_jjStopAtPos(tm, 0, RBRACE);
  default:
    return 1;
  }
}