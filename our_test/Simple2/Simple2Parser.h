#ifndef SIMPLE2_PARSER_H
#define SIMPLE2_PARSER_H

#include "Token.h"
#include "CharStream.h"
#include "Simple2TokenManager.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct ParseTreeNode ParseTreeNode;
typedef struct Simple2Parser Simple2Parser;

typedef struct ParseTreeNode {
  int type;
  char *value;
  struct ParseTreeNode **children;
  int childCount;
  int capacity;
} ParseTreeNode;

typedef struct Simple2Parser {
  Simple2TokenManager *tokenManager;
  Token *token;
  Token *jj_lastConsumer;
  int jj_kind;
  int *jj_expentries;
  int jj_expentries_len;
  int jj_err_sync;
  int errorCount;
  int traceDepth;
  int traceEnabled;
  ErrorHandler *errorHandler;
} Simple2Parser;

ParseTreeNode* ParseTreeNode_New(int type, const char *value);
void ParseTreeNode_AddChild(ParseTreeNode *parent, ParseTreeNode *child);
void ParseTreeNode_Delete(ParseTreeNode *node);
void ParseTreeNode_Print(ParseTreeNode *node, int indent);

Simple2Parser* Simple2Parser_New(CharStream *stream);
void Simple2Parser_Delete(Simple2Parser *p);
void Simple2Parser_Start(Simple2Parser *p);
Token* Simple2Parser_Consume(Simple2Parser *p, int kind);
Token* Simple2Parser_PeekToken(Simple2Parser *p);
int Simple2Parser_Lookahead(Simple2Parser *p, int kind);
void Simple2Parser_SkipUntil(Simple2Parser *p, int kind);
void Simple2Parser_Enable_Tracing(Simple2Parser *p);
void Simple2Parser_Disable_Tracing(Simple2Parser *p);

ParseTreeNode* Simple2_Input(Simple2Parser *p);
ParseTreeNode* Simple2_MatchedBraces(Simple2Parser *p);

#endif
