#include "Token.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

Token* Token_New(int kind, const char *image) {
  Token *t = (Token*)malloc(sizeof(Token));
  if (!t) return NULL;
  
  memset(t, 0, sizeof(Token));
  
  t->kind = kind;
  t->next = NULL;
  t->specialToken = NULL;
  t->beginLine = 0;
  t->endLine = 0;
  t->beginColumn = 0;
  t->endColumn = 0;
  
  if (image && strlen(image) > 0) {
    t->image = (char*)malloc(strlen(image) + 1);
    if (t->image) {
      strcpy(t->image, image);
    } else {
      return NULL;
    }
  } else {
    t->image = (char*)malloc(1);
    if (t->image) {
      t->image[0] = '\0';
    } else {
      return NULL;
    }
  }
  
  return t;
}

Token* Token_NewWithDefaults(void) {
  return Token_New(0, "");
}

/* ✅ 删除单个 token - 不删除链表 */
void Token_Delete(Token *t) {
  if (!t) return;
  
  /* ✅ 只删除当前 token，不删除 next 或 specialToken */
  if (t->image) {
    free(t->image);
    t->image = NULL;
  }
  free(t);
}

/* ✅ 删除整个 token 链表 */
void Token_DeleteList(Token *t) {
  Token *current = t;
  while (current) {
    Token *next = current->next;
    
    if (current->image) {
      free(current->image);
      current->image = NULL;
    }
    
    /* ✅ 递归删除 specialToken */
    if (current->specialToken) {
      Token_DeleteList(current->specialToken);
      current->specialToken = NULL;
    }
    
    free(current);
    current = next;
  }
}
