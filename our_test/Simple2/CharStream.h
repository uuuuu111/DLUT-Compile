#ifndef CHARSTREAM_H
#define CHARSTREAM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* CharStream 结构定义（完整定义，而不是前向声明） */
typedef struct
{
    const char *input;
    int pos;
    int length;
    int beginLine;
    int beginColumn;
    int endLine;
    int endColumn;
    int endOfInput;
} CharStream;

/* CharStream 函数声明 */
CharStream *CharStream_Create(const char *input);
char CharStream_BeginToken(CharStream *cs);
char CharStream_ReadChar(CharStream *cs);
int CharStream_EndOfInput(CharStream *cs);
void CharStream_Backup(CharStream *cs, int amount);
void CharStream_Delete(CharStream *cs);

#endif /* CHARSTREAM_H */