#include "CharStream.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

CharStream* CharStream_New(FILE *f) {
  CharStream *cs = (CharStream*)malloc(sizeof(CharStream));
  if (!cs) return NULL;
  
  memset(cs, 0, sizeof(CharStream));
  cs->inputStream = f;
  cs->endOfInput = 0;
  cs->beginLine = 1;
  cs->endLine = 1;
  cs->beginColumn = 0;
  cs->endColumn = 0;
  cs->bufferSize = 1024;
  cs->buffer = (char*)malloc(cs->bufferSize);
  if (!cs->buffer) {
    free(cs);
    return NULL;
  }
  memset(cs->buffer, 0, cs->bufferSize);
  cs->bufferPos = 0;
  return cs;
}

void CharStream_Delete(CharStream *cs) {
  if (!cs) return;
  if (cs->buffer) free(cs->buffer);
  free(cs);
}

int CharStream_EndOfInput(CharStream *cs) {
  if (!cs) return 1;
  return cs->endOfInput || feof(cs->inputStream);
}

char CharStream_BeginToken(CharStream *cs) {
  if (!cs) return 0;
  cs->beginLine = cs->endLine;
  cs->beginColumn = cs->endColumn;
  CharStream_ResetBuffer(cs);
  return CharStream_ReadChar(cs);
}

char CharStream_ReadChar(CharStream *cs) {
  if (!cs || !cs->inputStream) return 0;
  
  int c = fgetc(cs->inputStream);
  if (c == EOF) {
    cs->endOfInput = 1;
    return 0;
  }
  
  /* ✅ 更新行列信息 */
  if (c == '\n') {
    cs->endLine++;
    cs->endColumn = 0;
  } else {
    cs->endColumn++;
  }
  
  /* ✅ 缓冲字符 */
  if (cs->bufferPos < cs->bufferSize - 1) {
    cs->buffer[cs->bufferPos++] = (char)c;
    cs->buffer[cs->bufferPos] = '\0';
  }
  
  return (char)c;
}

void CharStream_Backup(CharStream *cs, int count) {
  if (!cs || !cs->inputStream) return;
  for (int i = 0; i < count; i++) {
    ungetc(fgetc(cs->inputStream), cs->inputStream);
  }
}

/* ✅ 获取缓冲的字符串 */
char* CharStream_GetImage(CharStream *cs) {
  if (!cs || !cs->buffer) return "";
  return cs->buffer;
}

/* ✅ 重置缓冲 */
void CharStream_ResetBuffer(CharStream *cs) {
  if (!cs || !cs->buffer) return;
  memset(cs->buffer, 0, cs->bufferSize);
  cs->bufferPos = 0;
}
