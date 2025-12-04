#ifndef SIMPLE1_PARSER_H
#define SIMPLE1_PARSER_H

#include "Token.h"
#include "CharStream.h"
#include "Simple1TokenManager.h"
#include <stdlib.h>
#include <stdio.h>

/* Forward declarations */
typedef struct ParseTreeNode ParseTreeNode;
typedef struct Simple1Parser Simple1Parser;

/* Parse tree node structure */
typedef struct ParseTreeNode {
  int type;
  char *value;
  struct ParseTreeNode **children;
  int childCount;
  int capacity;
} ParseTreeNode;

/* Parser structure */
typedef struct Simple1Parser {
  Simple1TokenManager *tokenManager;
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
} Simple1Parser;

/* Parse tree functions */
ParseTreeNode* ParseTreeNode_New(int type, const char *value);
void ParseTreeNode_AddChild(ParseTreeNode *parent, ParseTreeNode *child);
void ParseTreeNode_Delete(ParseTreeNode *node);
void ParseTreeNode_Print(ParseTreeNode *node, int indent);

/* Parser functions */
Simple1Parser* Simple1Parser_New(CharStream *stream);
void Simple1Parser_Delete(Simple1Parser *p);
void Simple1Parser_Start(Simple1Parser *p);
Token* Simple1Parser_Consume(Simple1Parser *p, int kind);
Token* Simple1Parser_PeekToken(Simple1Parser *p);
int Simple1Parser_Lookahead(Simple1Parser *p, int kind);
void Simple1Parser_SkipUntil(Simple1Parser *p, int kind);
void Simple1Parser_Enable_Tracing(Simple1Parser *p);
void Simple1Parser_Disable_Tracing(Simple1Parser *p);

/* Production rules */
ParseTreeNode* Simple1_Input(Simple1Parser *p);
ParseTreeNode* Simple1_MatchedBraces(Simple1Parser *p);

#endif
