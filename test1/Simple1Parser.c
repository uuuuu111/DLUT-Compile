/* Simple1Parser.c */
#include "Simple1Parser.h"
#include "TokenMgrError.h"
/* Simple1Parser.c */
#include "Simple1Parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Parse tree node functions */
ParseTreeNode* ParseTreeNode_New(int type, const char *value) {
  ParseTreeNode *node = (ParseTreeNode*)malloc(sizeof(ParseTreeNode));
  if (!node) return NULL;
  
  node->type = type;
  node->value = NULL;
  if (value) {
    node->value = (char*)malloc(strlen(value) + 1);
    if (node->value) strcpy(node->value, value);
  }
  node->children = NULL;
  node->childCount = 0;
  node->capacity = 0;
  return node;
}

void ParseTreeNode_AddChild(ParseTreeNode *parent, ParseTreeNode *child) {
  if (!parent || !child) return;
  
  if (parent->childCount >= parent->capacity) {
    parent->capacity = (parent->capacity == 0) ? 10 : parent->capacity * 2;
    ParseTreeNode **newChildren = (ParseTreeNode**)realloc(parent->children, 
                                    parent->capacity * sizeof(ParseTreeNode*));
    if (!newChildren) return;
    parent->children = newChildren;
  }
  parent->children[parent->childCount++] = child;
}

void ParseTreeNode_Delete(ParseTreeNode *node) {
  if (!node) return;
  if (node->value) free(node->value);
  for (int i = 0; i < node->childCount; i++) {
    ParseTreeNode_Delete(node->children[i]);
  }
  if (node->children) free(node->children);
  free(node);
}

void ParseTreeNode_Print(ParseTreeNode *node, int indent) {
  if (!node) return;
  
  for (int i = 0; i < indent; i++) printf("  ");
  
  switch (node->type) {
    case 0:
      printf("Input");
      break;
    case 1:
      printf("MatchedBraces");
      break;
    case 2:
      if (node->value && strlen(node->value) > 0) {
        printf("Token[%s]", node->value);
      } else {
        printf("Token[]");
      }
      break;
    default:
      printf("Node(type=%d)", node->type);
  }
  printf("\n");
  
  for (int i = 0; i < node->childCount; i++) {
    ParseTreeNode_Print(node->children[i], indent + 1);
  }
}

/* Parser creation and destruction */
Simple1Parser* Simple1Parser_New(CharStream *stream) {
  Simple1Parser *p = (Simple1Parser*)malloc(sizeof(Simple1Parser));
  if (!p) return NULL;
  memset(p, 0, sizeof(Simple1Parser));
  p->tokenManager = Simple1TokenManager_New(stream);
  if (!p->tokenManager) {
    free(p);
    return NULL;
  }
  p->jj_expentries = (int*)malloc(sizeof(int) * 256);
  if (!p->jj_expentries) {
    Simple1TokenManager_Delete(p->tokenManager);
    free(p);
    return NULL;
  }
  p->jj_expentries_len = 0;
  p->errorHandler = (ErrorHandler*)malloc(sizeof(ErrorHandler));
  if (!p->errorHandler) {
    free(p->jj_expentries);
    Simple1TokenManager_Delete(p->tokenManager);
    free(p);
    return NULL;
  }
  p->errorHandler->errorCount = 0;
  p->errorCount = 0;
  p->traceEnabled = 0;
  p->traceDepth = 0;
  return p;
}

void Simple1Parser_Delete(Simple1Parser *p) {
  if (!p) return;
  if (p->tokenManager) Simple1TokenManager_Delete(p->tokenManager);
  if (p->jj_expentries) free(p->jj_expentries);
  if (p->token) Token_Delete(p->token);
  
  /* ✅ 只删除单个 jj_lastConsumer，不删除链表 */
  if (p->jj_lastConsumer) {
    Token_Delete(p->jj_lastConsumer);
  }
  
  if (p->errorHandler) free(p->errorHandler);
  free(p);
}

void Simple1Parser_Start(Simple1Parser *p) {
  if (!p || !p->tokenManager) {
    fprintf(stderr, "Parser not initialized\n");
    return;
  }
  p->token = Simple1TokenManager_GetNextToken(p->tokenManager);
  p->errorCount = 0;
  fprintf(stderr, "[Parser] Started, initial token: kind=%d\n", p->token ? p->token->kind : -1);
}

Token* Simple1Parser_Consume(Simple1Parser *p, int kind) {
  Token *oldToken;
  
  if (!p || !p->tokenManager) {
    fprintf(stderr, "ERROR: Parser not initialized\n");
    return NULL;
  }
  
  fprintf(stderr, "[Parser] Consume: expecting kind=%d, current kind=%d\n", kind, p->token ? p->token->kind : -1);
  
  if (p->token && p->token->kind == kind) {
    oldToken = p->token;
    fprintf(stderr, "[Parser] Consume: matched kind=%d, image='%s'\n", kind, oldToken->image ? oldToken->image : "");
    
    /* ✅ 获取下一个 token */
    p->token = Simple1TokenManager_GetNextToken(p->tokenManager);
    fprintf(stderr, "[Parser] After GetNextToken: new kind=%d\n", p->token ? p->token->kind : -1);
    fflush(stderr);
    
    /* ✅ 不在这里删除！只保存引用 */
    p->jj_lastConsumer = oldToken;
    
    return oldToken;
  }
  
  p->errorCount++;
  fprintf(stderr, "Parse error: expected token kind %d, got kind %d\n", kind, p->token ? p->token->kind : -1);
  fflush(stderr);
  return NULL;
}

Token* Simple1Parser_PeekToken(Simple1Parser *p) {
  if (!p || !p->tokenManager) return NULL;
  return p->token;
}

int Simple1Parser_Lookahead(Simple1Parser *p, int kind) {
  if (!p || !p->tokenManager) return 0;
  return p->token && p->token->kind == kind;
}

void Simple1Parser_SkipUntil(Simple1Parser *p, int kind) {
  if (!p || !p->tokenManager) return;
  while (p->token && p->token->kind != kind && p->token->kind != 0) {
    p->token = Simple1TokenManager_GetNextToken(p->tokenManager);
  }
}

void Simple1Parser_Enable_Tracing(Simple1Parser *p) {
  if (p) p->traceEnabled = 1;
}

void Simple1Parser_Disable_Tracing(Simple1Parser *p) {
  if (p) p->traceEnabled = 0;
}


/* ✅ Production: Input ::= (MatchedBraces)* EOF */
ParseTreeNode* Simple1_Input(Simple1Parser *p) {
  ParseTreeNode *node = NULL;
  
  if (!p) return NULL;
  
  fprintf(stderr, "[Parser] Entering Input\n");
  
  /* type=0 for Input node */
  node = ParseTreeNode_New(0, "Input");
  if (!node) return NULL;
  
  /* Zero or more MatchedBraces */
  fprintf(stderr, "[Parser] Input: checking loop, p->token->kind=%d\n", p->token ? p->token->kind : -1);
  
  while (p->token != NULL && p->token->kind == 3) {  /* 3 = '{' */
    fprintf(stderr, "[Parser] Input: calling MatchedBraces\n");
    ParseTreeNode *braces = Simple1_MatchedBraces(p);
    
    if (braces) {
      fprintf(stderr, "[Parser] Input: got MatchedBraces, adding to tree\n");
      ParseTreeNode_AddChild(node, braces);
    } else {
      fprintf(stderr, "[Parser] Input: MatchedBraces failed\n");
      p->errorCount++;
      break;
    }
    
    fprintf(stderr, "[Parser] Input: after MatchedBraces, p->token->kind=%d\n", p->token ? p->token->kind : -1);
  }
  
  /* Expect EOF (kind=0) */
  fprintf(stderr, "[Parser] Input: checking EOF, p->token=%p, kind=%d\n", (void*)p->token, p->token ? p->token->kind : -1);
  
  if (!p->token || p->token->kind != 0) {
    p->errorCount++;
    fprintf(stderr, "[Parser] Expected EOF, got kind %d\n", p->token ? p->token->kind : -1);
  }
  
  fprintf(stderr, "[Parser] Exiting Input, errorCount=%d\n", p->errorCount);
  return node;
}

/* ✅ Production: MatchedBraces ::= \"{\" (MatchedBraces)* \"}\" */
ParseTreeNode* Simple1_MatchedBraces(Simple1Parser *p) {
  ParseTreeNode *node = NULL;
  Token *tok = NULL;
  
  if (!p) return NULL;
  
  fprintf(stderr, "[Parser] Entering MatchedBraces\n");
  
  /* type=1 for MatchedBraces node */
  node = ParseTreeNode_New(1, "MatchedBraces");
  if (!node) return NULL;
  
  /* ✅ Consume '{' (kind=3) */
  fprintf(stderr, "[Parser] MatchedBraces: consuming '{'\n");
  tok = Simple1Parser_Consume(p, 3);
  if (!tok) {
    fprintf(stderr, "[Parser] MatchedBraces: failed to consume '{'\n");
    ParseTreeNode_Delete(node);
    return NULL;
  }
  
  /* ✅ type=2 for Token leaf node */
  ParseTreeNode *openBrace = ParseTreeNode_New(2, tok->image ? tok->image : "{");
  ParseTreeNode_AddChild(node, openBrace);
  /* ✅ 不删除 tok - 它由 p->jj_lastConsumer 管理 */
  
  /* ✅ Zero or more nested MatchedBraces */
  fprintf(stderr, "[Parser] MatchedBraces: nested loop check, p->token->kind=%d\n", p->token ? p->token->kind : -1);
  
  while (p->token != NULL && p->token->kind == 3) {  /* 3 = '{' */
    fprintf(stderr, "[Parser] MatchedBraces: recursive call\n");
    ParseTreeNode *nested = Simple1_MatchedBraces(p);
    
    if (nested) {
      fprintf(stderr, "[Parser] MatchedBraces: got nested, adding to tree\n");
      ParseTreeNode_AddChild(node, nested);
    } else {
      fprintf(stderr, "[Parser] MatchedBraces: nested failed\n");
      p->errorCount++;
      break;
    }
  }
  
  /* ✅ Consume '}' (kind=4) */
  fprintf(stderr, "[Parser] MatchedBraces: consuming '}'\n");
  tok = Simple1Parser_Consume(p, 4);
  if (!tok) {
    fprintf(stderr, "[Parser] MatchedBraces: failed to consume '}'\n");
    ParseTreeNode_Delete(node);
    return NULL;
  }
  
  /* ✅ type=2 for Token leaf node */
  ParseTreeNode *closeBrace = ParseTreeNode_New(2, tok->image ? tok->image : "}");
  ParseTreeNode_AddChild(node, closeBrace);
  /* ✅ 不删除 tok - 它由 p->jj_lastConsumer 管理 */
  
  fprintf(stderr, "[Parser] Exiting MatchedBraces\n");
  return node;
}

