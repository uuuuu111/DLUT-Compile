#ifndef CHARSTREAM_H
#define CHARSTREAM_H

#include <stdio.h>
#include <stdlib.h>

typedef struct CharStream {
  FILE *inputStream;
  int endOfInput;
  int beginLine;
  int endLine;
  int beginColumn;
  int endColumn;
  char *buffer;
  int bufferSize;
  int bufferPos;
} CharStream;

CharStream* CharStream_New(FILE *f);
void CharStream_Delete(CharStream *cs);
int CharStream_EndOfInput(CharStream *cs);
char CharStream_BeginToken(CharStream *cs);
char CharStream_ReadChar(CharStream *cs);
void CharStream_Backup(CharStream *cs, int count);
char* CharStream_GetImage(CharStream *cs);
void CharStream_ResetBuffer(CharStream *cs);

#endif
