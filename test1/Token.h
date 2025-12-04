#ifndef TOKEN_H
#define TOKEN_H

#include <stdlib.h>
#include <string.h>

typedef struct Token {
  int kind;
  char *image;
  int beginLine;
  int endLine;
  int beginColumn;
  int endColumn;
  struct Token *next;
  struct Token *specialToken;
} Token;

Token* Token_New(int kind, const char *image);
void Token_Delete(Token *t);
Token* Token_NewWithDefaults(void);
void Token_DeleteList(Token *t);  /* ✅ 新增 */

#endif
