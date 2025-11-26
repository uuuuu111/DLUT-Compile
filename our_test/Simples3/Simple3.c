/* Simple3.c */
#include "Simple3.h"
#include "TokenMgrError.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "JavaCC.h"
#include "CharStream.h"
#include "Token.h"
#include "TokenManager.h"
#include "Simple3Constants.h"
#include "ErrorHandler.h"

typedef struct JJCalls {
  int gen;
  int arg;
  struct JJCalls* next;
  Token* first;
} JJCalls;

typedef struct Simple3 {
  TokenManager *token_source;
  CharStream *jj_input_stream;
  Token *token;
  Token *jj_nt;
  int jj_ntk;
  JJCalls jj_2_rtns[1];
  int jj_rescan;
  int jj_gc;
  Token *jj_scanpos, *jj_lastpos;
  int jj_la;
  int jj_lookingAhead;
  int jj_semLA;
  int jj_gen;
  int jj_la1[1];
  ErrorHandler *errorHandler;
  int hasError;
  Token *head;
  int jj_kind;
  int indent;
  int trace;
  int jj_done;
} Simple3;

Simple3* Simple3_New(TokenManager *tokenManager) {
  Simple3 *parser = (Simple3*)malloc(sizeof(Simple3));
  if (!parser) return NULL;
  memset(parser, 0, sizeof(Simple3));
  parser->token_source = tokenManager;
  parser->head = parser->token = (Token*)malloc(sizeof(Token));
  memset(parser->token, 0, sizeof(Token));
  parser->token->kind = 0;
  parser->token->next = NULL;
  parser->errorHandler = (ErrorHandler*)malloc(sizeof(ErrorHandler));
  parser->trace = 0;
  parser->jj_ntk = -1;
  return parser;
}

void Simple3_Delete(Simple3 *parser) {
  if (!parser) return;
  if (parser->head) {
    Token *t = parser->head;
    while (t) {
      Token *next = t->next;
      free(t);
      t = next;
    }
  }
  if (parser->errorHandler) {
    free(parser->errorHandler);
  }
  free(parser);
}

Token* Simple3_jj_consume_token(Simple3 *parser, int kind) {
  Token *oldToken;
  if ((oldToken = parser->token)->next != NULL)
    parser->token = parser->token->next;
  else
    parser->token = parser->token->next = parser->token_source->getNextToken(parser->token_source);
  parser->jj_ntk = -1;
  if (parser->token->kind == kind) {
    parser->jj_gen++;
    return parser->token;
  }
  parser->token = oldToken;
  parser->hasError = 1;
  return parser->token;
}

Token* Simple3_getNextToken(Simple3 *parser) {
  if (parser->token->next != NULL)
    parser->token = parser->token->next;
  else
    parser->token = parser->token->next = parser->token_source->getNextToken(parser->token_source);
  parser->jj_ntk = -1;
  parser->jj_gen++;
  return parser->token;
}

Token* Simple3_getToken(Simple3 *parser, int index) {
  Token *t = parser->token;
  for (int i = 0; i < index; i++) {
    if (t->next != NULL)
      t = t->next;
    else
      t = t->next = parser->token_source->getNextToken(parser->token_source);
  }
  return t;
}

void Simple3_parseError(Simple3 *parser) {
  fprintf(stderr, "Parse error at token\n");
}


void Simple3::Input() {int count;
    if (!hasError) {
    count = MatchedBraces();
    }
    if (!hasError) {
    jj_consume_token(0);
    }
System.out.println(\"The levels of nesting is \" + count);
}


int Simple3::MatchedBraces() {int nested_count=0;
    if (!hasError) {
    jj_consume_token(LBRACE);
    }
    if (!hasError) {
    switch ((jj_ntk==-1)?jj_ntk_f():jj_ntk) {
    case LBRACE:{
      if (!hasError) {
      nested_count = MatchedBraces();
      }
      break;
      }
    default:
      jj_la1[0] = jj_gen;
      ;
    }
    }
    if (!hasError) {
    jj_consume_token(RBRACE);
    }
{if ("" != null) return ++nested_count;}
    throw "Missing return statement in function";
assert(false);
}

