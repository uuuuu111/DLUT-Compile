#ifndef SIMPLE3_PARSER_H
#define SIMPLE3_PARSER_H

#include "Token.h"
#include "CharStream.h"
#include "Simple3TokenManager.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct ParseTreeNode ParseTreeNode;
typedef struct Simple3Parser Simple3Parser;

typedef struct ParseTreeNode {
  int type;
  char *value;
  struct ParseTreeNode **children;
  int childCount;
  int capacity;
} ParseTreeNode;

typedef struct Simple3Parser {
  Simple3TokenManager *tokenManager;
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
} Simple3Parser;

ParseTreeNode* ParseTreeNode_New(int type, const char *value);
void ParseTreeNode_AddChild(ParseTreeNode *parent, ParseTreeNode *child);
void ParseTreeNode_Delete(ParseTreeNode *node);
void ParseTreeNode_Print(ParseTreeNode *node, int indent);

Simple3Parser* Simple3Parser_New(CharStream *stream);
void Simple3Parser_Delete(Simple3Parser *p);
void Simple3Parser_Start(Simple3Parser *p);
Token* Simple3Parser_Consume(Simple3Parser *p, int kind);
Token* Simple3Parser_PeekToken(Simple3Parser *p);
int Simple3Parser_Lookahead(Simple3Parser *p, int kind);
void Simple3Parser_SkipUntil(Simple3Parser *p, int kind);
void Simple3Parser_Enable_Tracing(Simple3Parser *p);
void Simple3Parser_Disable_Tracing(Simple3Parser *p);

ParseTreeNode* Simple3_Input(Simple3Parser *p);
ParseTreeNode* Simple3_MatchedBraces(Simple3Parser *p);

#endif
