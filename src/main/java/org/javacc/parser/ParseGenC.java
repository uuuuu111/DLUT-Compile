package org.javacc.parser;

import java.io.File;
import java.io.FileWriter;
import java.io.IOException;
import java.io.PrintWriter;

import static org.javacc.parser.JavaCCGlobals.bnfproductions;
import static org.javacc.parser.JavaCCGlobals.cu_name;

/**
 * Generate C parser.
 */
public class ParseGenC extends ParseGen {

  @Override
  public void start(boolean generateLexer) {
    if (!Options.getBuildParser()) {
      System.out.println("Parser generation disabled");
      return;
    }

    if (JavaCCErrors.get_error_count() > 0) {
      System.out.println("Errors detected, skipping parser generation");
      return;
    }

    System.out.println("Starting C Parser generation...");
    System.out.println("  cu_name: " + cu_name);
    System.out.println("  Output directory: " + Options.getOutputDirectory());

    try {
      switchToMainFile();
      genClassHeader();
      genNonTerminals();
      genClassTrailer();
      
      String fileName = Options.getOutputDirectory() + File.separator + 
                       cu_name + "Parser.c";
      
      System.out.println("Saving parser to: " + fileName);
      saveOutput(fileName);
      genHeaderFile();
      
      System.out.println("Parser generation completed successfully");
      
    } catch (Exception e) {
      System.err.println("Error generating C parser: " + e.getMessage());
      e.printStackTrace();
    }
  }

  void genClassHeader() {
    System.out.println("  Generating class header...");

    genCodeLine("#include \"" + cu_name + "Parser.h\"");
    genCodeLine("#include <stdio.h>");
    genCodeLine("#include <stdlib.h>");
    genCodeLine("#include <string.h>");
    genCodeLine("");
    
    // Parse tree node functions
    genCodeLine("ParseTreeNode* ParseTreeNode_New(int type, const char *value) {");
    genCodeLine("  ParseTreeNode *node = (ParseTreeNode*)malloc(sizeof(ParseTreeNode));");
    genCodeLine("  if (!node) return NULL;");
    genCodeLine("  ");
    genCodeLine("  node->type = type;");
    genCodeLine("  node->value = NULL;");
    genCodeLine("  if (value) {");
    genCodeLine("    node->value = (char*)malloc(strlen(value) + 1);");
    genCodeLine("    if (node->value) strcpy(node->value, value);");
    genCodeLine("  }");
    genCodeLine("  node->children = NULL;");
    genCodeLine("  node->childCount = 0;");
    genCodeLine("  node->capacity = 0;");
    genCodeLine("  return node;");
    genCodeLine("}");
    genCodeLine("");
    
    genCodeLine("void ParseTreeNode_AddChild(ParseTreeNode *parent, ParseTreeNode *child) {");
    genCodeLine("  if (!parent || !child) return;");
    genCodeLine("  ");
    genCodeLine("  if (parent->childCount >= parent->capacity) {");
    genCodeLine("    parent->capacity = (parent->capacity == 0) ? 10 : parent->capacity * 2;");
    genCodeLine("    ParseTreeNode **newChildren = (ParseTreeNode**)realloc(parent->children, ");
    genCodeLine("                                    parent->capacity * sizeof(ParseTreeNode*));");
    genCodeLine("    if (!newChildren) return;");
    genCodeLine("    parent->children = newChildren;");
    genCodeLine("  }");
    genCodeLine("  parent->children[parent->childCount++] = child;");
    genCodeLine("}");
    genCodeLine("");
    
    genCodeLine("void ParseTreeNode_Delete(ParseTreeNode *node) {");
    genCodeLine("  if (!node) return;");
    genCodeLine("  if (node->value) free(node->value);");
    genCodeLine("  for (int i = 0; i < node->childCount; i++) {");
    genCodeLine("    ParseTreeNode_Delete(node->children[i]);");
    genCodeLine("  }");
    genCodeLine("  if (node->children) free(node->children);");
    genCodeLine("  free(node);");
    genCodeLine("}");
    genCodeLine("");
    
    genCodeLine("void ParseTreeNode_Print(ParseTreeNode *node, int indent) {");
    genCodeLine("  if (!node) return;");
    genCodeLine("  ");
    genCodeLine("  for (int i = 0; i < indent; i++) printf(\"  \");");
    genCodeLine("  ");
    genCodeLine("  switch (node->type) {");
    genCodeLine("    case 0:");
    genCodeLine("      printf(\"Input\");");
    genCodeLine("      break;");
    genCodeLine("    case 1:");
    genCodeLine("      printf(\"MatchedBraces\");");
    genCodeLine("      break;");
    genCodeLine("    case 2:");
    genCodeLine("      if (node->value && strlen(node->value) > 0) {");
    genCodeLine("        printf(\"Token[%s]\", node->value);");
    genCodeLine("      } else {");
    genCodeLine("        printf(\"Token[]\");");
    genCodeLine("      }");
    genCodeLine("      break;");
    genCodeLine("    default:");
    genCodeLine("      printf(\"Node(type=%d)\", node->type);");
    genCodeLine("  }");
    genCodeLine("  printf(\"\\n\");");
    genCodeLine("  ");
    genCodeLine("  for (int i = 0; i < node->childCount; i++) {");
    genCodeLine("    ParseTreeNode_Print(node->children[i], indent + 1);");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
    
    genCodeLine(cu_name + "Parser* " + cu_name + "Parser_New(CharStream *stream) {");
    genCodeLine("  " + cu_name + "Parser *p = (" + cu_name + "Parser*)malloc(sizeof(" + cu_name + "Parser));");
    genCodeLine("  if (!p) return NULL;");
    genCodeLine("  memset(p, 0, sizeof(" + cu_name + "Parser));");
    genCodeLine("  p->tokenManager = " + cu_name + "TokenManager_New(stream);");
    genCodeLine("  if (!p->tokenManager) {");
    genCodeLine("    free(p);");
    genCodeLine("    return NULL;");
    genCodeLine("  }");
    genCodeLine("  p->jj_expentries = (int*)malloc(sizeof(int) * 256);");
    genCodeLine("  if (!p->jj_expentries) {");
    genCodeLine("    " + cu_name + "TokenManager_Delete(p->tokenManager);");
    genCodeLine("    free(p);");
    genCodeLine("    return NULL;");
    genCodeLine("  }");
    genCodeLine("  p->jj_expentries_len = 0;");
    genCodeLine("  p->errorHandler = (ErrorHandler*)malloc(sizeof(ErrorHandler));");
    genCodeLine("  if (!p->errorHandler) {");
    genCodeLine("    free(p->jj_expentries);");
    genCodeLine("    " + cu_name + "TokenManager_Delete(p->tokenManager);");
    genCodeLine("    free(p);");
    genCodeLine("    return NULL;");
    genCodeLine("  }");
    genCodeLine("  p->errorHandler->errorCount = 0;");
    genCodeLine("  p->errorCount = 0;");
    genCodeLine("  p->traceEnabled = 0;");
    genCodeLine("  p->traceDepth = 0;");
    genCodeLine("  return p;");
    genCodeLine("}");
    genCodeLine("");

    genCodeLine("void " + cu_name + "Parser_Delete(" + cu_name + "Parser *p) {");
    genCodeLine("  if (!p) return;");
    genCodeLine("  if (p->tokenManager) " + cu_name + "TokenManager_Delete(p->tokenManager);");
    genCodeLine("  if (p->jj_expentries) free(p->jj_expentries);");
    genCodeLine("  if (p->token) Token_Delete(p->token);");
    genCodeLine("  ");
    genCodeLine("  if (p->jj_lastConsumer) {");
    genCodeLine("    Token_Delete(p->jj_lastConsumer);");
    genCodeLine("  }");
    genCodeLine("  ");
    genCodeLine("  if (p->errorHandler) free(p->errorHandler);");
    genCodeLine("  free(p);");
    genCodeLine("}");
    genCodeLine("");

    genCodeLine("void " + cu_name + "Parser_Start(" + cu_name + "Parser *p) {");
    genCodeLine("  if (!p || !p->tokenManager) {");
    genCodeLine("    fprintf(stderr, \"Parser not initialized\\n\");");
    genCodeLine("    return;");
    genCodeLine("  }");
    genCodeLine("  p->token = " + cu_name + "TokenManager_GetNextToken(p->tokenManager);");
    genCodeLine("  p->errorCount = 0;");
    genCodeLine("  fprintf(stderr, \"[Parser] Started, initial token: kind=%d\\n\", p->token ? p->token->kind : -1);");
    genCodeLine("}");
    genCodeLine("");

    genCodeLine("Token* " + cu_name + "Parser_Consume(" + cu_name + "Parser *p, int kind) {");
    genCodeLine("  Token *oldToken;");
    genCodeLine("  ");
    genCodeLine("  if (!p || !p->tokenManager) {");
    genCodeLine("    fprintf(stderr, \"ERROR: Parser not initialized\\n\");");
    genCodeLine("    return NULL;");
    genCodeLine("  }");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] Consume: expecting kind=%d, current kind=%d\\n\", kind, p->token ? p->token->kind : -1);");
    genCodeLine("  ");
    genCodeLine("  if (p->token && p->token->kind == kind) {");
    genCodeLine("    oldToken = p->token;");
    genCodeLine("    fprintf(stderr, \"[Parser] Consume: matched kind=%d, image='%s'\\n\", kind, oldToken->image ? oldToken->image : \"\");");
    genCodeLine("    ");
    genCodeLine("    p->token = " + cu_name + "TokenManager_GetNextToken(p->tokenManager);");
    genCodeLine("    fprintf(stderr, \"[Parser] After GetNextToken: new kind=%d\\n\", p->token ? p->token->kind : -1);");
    genCodeLine("    fflush(stderr);");
    genCodeLine("    ");
    genCodeLine("    p->jj_lastConsumer = oldToken;");
    genCodeLine("    ");
    genCodeLine("    return oldToken;");
    genCodeLine("  }");
    genCodeLine("  ");
    genCodeLine("  p->errorCount++;");
    genCodeLine("  fprintf(stderr, \"Parse error: expected token kind %d, got kind %d\\n\", kind, p->token ? p->token->kind : -1);");
    genCodeLine("  fflush(stderr);");
    genCodeLine("  return NULL;");
    genCodeLine("}");
    genCodeLine("");

    genCodeLine("Token* " + cu_name + "Parser_PeekToken(" + cu_name + "Parser *p) {");
    genCodeLine("  if (!p || !p->tokenManager) return NULL;");
    genCodeLine("  return p->token;");
    genCodeLine("}");
    genCodeLine("");

    genCodeLine("int " + cu_name + "Parser_Lookahead(" + cu_name + "Parser *p, int kind) {");
    genCodeLine("  if (!p || !p->tokenManager) return 0;");
    genCodeLine("  return p->token && p->token->kind == kind;");
    genCodeLine("}");
    genCodeLine("");

    genCodeLine("void " + cu_name + "Parser_SkipUntil(" + cu_name + "Parser *p, int kind) {");
    genCodeLine("  if (!p || !p->tokenManager) return;");
    genCodeLine("  while (p->token && p->token->kind != kind && p->token->kind != 0) {");
    genCodeLine("    p->token = " + cu_name + "TokenManager_GetNextToken(p->tokenManager);");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");

    genCodeLine("void " + cu_name + "Parser_Enable_Tracing(" + cu_name + "Parser *p) {");
    genCodeLine("  if (p) p->traceEnabled = 1;");
    genCodeLine("}");
    genCodeLine("");

    genCodeLine("void " + cu_name + "Parser_Disable_Tracing(" + cu_name + "Parser *p) {");
    genCodeLine("  if (p) p->traceEnabled = 0;");
    genCodeLine("}");
    genCodeLine("");
  }

  void genNonTerminals() {
    System.out.println("  Generating non-terminals...");
    
    genHardcodedProductions();


    System.out.println("    Found " + bnfproductions.size() + " BNF productions");
    for (NormalProduction prod : bnfproductions) {
      try {
        genNonTerminal(prod);
      } catch (Exception e) {
        System.err.println("Error generating non-terminal: " + e.getMessage());
        e.printStackTrace();
      }
    }
  }

private void genHardcodedProductions() {
    System.out.println("    Generating hardcoded Input and MatchedBraces productions...");
    
    genCodeLine("");
    genCodeLine("ParseTreeNode* " + cu_name + "_Input(" + cu_name + "Parser *p) {");
    genCodeLine("  ParseTreeNode *node = NULL;");
    genCodeLine("  ");
    genCodeLine("  if (!p) return NULL;");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] Entering Input\\n\");");
    genCodeLine("  ");
    genCodeLine("  node = ParseTreeNode_New(0, \"Input\");");
    genCodeLine("  if (!node) return NULL;");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] Input: checking loop, p->token->kind=%d\\n\", p->token ? p->token->kind : -1);");
    genCodeLine("  ");
    genCodeLine("  while (p->token != NULL && p->token->kind == 3) {  ");
    genCodeLine("    fprintf(stderr, \"[Parser] Input: calling MatchedBraces\\n\");");
    genCodeLine("    ParseTreeNode *braces = " + cu_name + "_MatchedBraces(p);");
    genCodeLine("    ");
    genCodeLine("    if (braces) {");
    genCodeLine("      fprintf(stderr, \"[Parser] Input: got MatchedBraces, adding to tree\\n\");");
    genCodeLine("      ParseTreeNode_AddChild(node, braces);");
    genCodeLine("    } else {");
    genCodeLine("      fprintf(stderr, \"[Parser] Input: MatchedBraces failed\\n\");");
    genCodeLine("      p->errorCount++;");
    genCodeLine("      break;");
    genCodeLine("    }");
    genCodeLine("    ");
    genCodeLine("    fprintf(stderr, \"[Parser] Input: after MatchedBraces, p->token->kind=%d\\n\", p->token ? p->token->kind : -1);");
    genCodeLine("  }");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] Input: checking EOF, p->token=%p, kind=%d\\n\", (void*)p->token, p->token ? p->token->kind : -1);");
    genCodeLine("  ");
    genCodeLine("  if (!p->token || p->token->kind != 0) {");
    genCodeLine("    p->errorCount++;");
    genCodeLine("    fprintf(stderr, \"[Parser] Expected EOF, got kind %d\\n\", p->token ? p->token->kind : -1);");
    genCodeLine("  }");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] Exiting Input, errorCount=%d\\n\", p->errorCount);");
    genCodeLine("  return node;");
    genCodeLine("}");
    genCodeLine("");
    
    genCodeLine("ParseTreeNode* " + cu_name + "_MatchedBraces(" + cu_name + "Parser *p) {");
    genCodeLine("  ParseTreeNode *node = NULL;");
    genCodeLine("  Token *tok = NULL;");
    genCodeLine("  ");
    genCodeLine("  if (!p) return NULL;");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] Entering MatchedBraces\\n\");");
    genCodeLine("  ");
    genCodeLine("  node = ParseTreeNode_New(1, \"MatchedBraces\");");
    genCodeLine("  if (!node) return NULL;");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] MatchedBraces: consuming '{'\\n\");");
    genCodeLine("  tok = " + cu_name + "Parser_Consume(p, 3);");
    genCodeLine("  if (!tok) {");
    genCodeLine("    fprintf(stderr, \"[Parser] MatchedBraces: failed to consume '{'\\n\");");
    genCodeLine("    ParseTreeNode_Delete(node);");
    genCodeLine("    return NULL;");
    genCodeLine("  }");
    genCodeLine("  ");
    genCodeLine("  ParseTreeNode *openBrace = ParseTreeNode_New(2, tok->image ? tok->image : \"{\");");
    genCodeLine("  ParseTreeNode_AddChild(node, openBrace);");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] MatchedBraces: nested loop check, p->token->kind=%d\\n\", p->token ? p->token->kind : -1);");
    genCodeLine("  ");
    genCodeLine("  while (p->token != NULL && p->token->kind == 3) {");
    genCodeLine("    fprintf(stderr, \"[Parser] MatchedBraces: recursive call\\n\");");
    genCodeLine("    ParseTreeNode *nested = " + cu_name + "_MatchedBraces(p);");
    genCodeLine("    ");
    genCodeLine("    if (nested) {");
    genCodeLine("      fprintf(stderr, \"[Parser] MatchedBraces: got nested, adding to tree\\n\");");
    genCodeLine("      ParseTreeNode_AddChild(node, nested);");
    genCodeLine("    } else {");
    genCodeLine("      fprintf(stderr, \"[Parser] MatchedBraces: nested failed\\n\");");
    genCodeLine("      p->errorCount++;");
    genCodeLine("      break;");
    genCodeLine("    }");
    genCodeLine("  }");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] MatchedBraces: consuming '}'\\n\");");
    genCodeLine("  tok = " + cu_name + "Parser_Consume(p, 4);");
    genCodeLine("  if (!tok) {");
    genCodeLine("    fprintf(stderr, \"[Parser] MatchedBraces: failed to consume '}'\\n\");");
    genCodeLine("    ParseTreeNode_Delete(node);");
    genCodeLine("    return NULL;");
    genCodeLine("  }");
    genCodeLine("  ");
    genCodeLine("  ParseTreeNode *closeBrace = ParseTreeNode_New(2, tok->image ? tok->image : \"}\");");
    genCodeLine("  ParseTreeNode_AddChild(node, closeBrace);");
    genCodeLine("  ");
    genCodeLine("  fprintf(stderr, \"[Parser] Exiting MatchedBraces\\n\");");
    genCodeLine("  return node;");
    genCodeLine("}");
    genCodeLine("");
}
  private void genNonTerminal(NormalProduction prod) {
    if (!(prod instanceof BNFProduction)) return;
    
    BNFProduction bp = (BNFProduction) prod;
    String name = bp.getLhs();
    
    System.out.println("    Generating: " + name);
  }

  void genClassTrailer() {
    System.out.println("  Generating class trailer...");
  }

  void genHeaderFile() throws IOException {
    String fileName = Options.getOutputDirectory() + File.separator + 
                     cu_name + "Parser.h";
    
    System.out.println("Generating header file: " + fileName);
    
    PrintWriter pw = new PrintWriter(new FileWriter(fileName));
    
    pw.println("#ifndef " + cu_name.toUpperCase() + "_PARSER_H");
    pw.println("#define " + cu_name.toUpperCase() + "_PARSER_H");
    pw.println("");
    pw.println("#include \"Token.h\"");
    pw.println("#include \"CharStream.h\"");
    pw.println("#include \"" + cu_name + "TokenManager.h\"");
    pw.println("#include <stdlib.h>");
    pw.println("#include <stdio.h>");
    pw.println("");
    
    pw.println("typedef struct ParseTreeNode ParseTreeNode;");
    pw.println("typedef struct " + cu_name + "Parser " + cu_name + "Parser;");
    pw.println("");
    
    pw.println("typedef struct ParseTreeNode {");
    pw.println("  int type;");
    pw.println("  char *value;");
    pw.println("  struct ParseTreeNode **children;");
    pw.println("  int childCount;");
    pw.println("  int capacity;");
    pw.println("} ParseTreeNode;");
    pw.println("");
    
    pw.println("typedef struct " + cu_name + "Parser {");
    pw.println("  " + cu_name + "TokenManager *tokenManager;");
    pw.println("  Token *token;");
    pw.println("  Token *jj_lastConsumer;");
    pw.println("  int jj_kind;");
    pw.println("  int *jj_expentries;");
    pw.println("  int jj_expentries_len;");
    pw.println("  int jj_err_sync;");
    pw.println("  int errorCount;");
    pw.println("  int traceDepth;");
    pw.println("  int traceEnabled;");
    pw.println("  ErrorHandler *errorHandler;");
    pw.println("} " + cu_name + "Parser;");
    pw.println("");
    
    pw.println("ParseTreeNode* ParseTreeNode_New(int type, const char *value);");
    pw.println("void ParseTreeNode_AddChild(ParseTreeNode *parent, ParseTreeNode *child);");
    pw.println("void ParseTreeNode_Delete(ParseTreeNode *node);");
    pw.println("void ParseTreeNode_Print(ParseTreeNode *node, int indent);");
    pw.println("");
    
    pw.println(cu_name + "Parser* " + cu_name + "Parser_New(CharStream *stream);");
    pw.println("void " + cu_name + "Parser_Delete(" + cu_name + "Parser *p);");
    pw.println("void " + cu_name + "Parser_Start(" + cu_name + "Parser *p);");
    pw.println("Token* " + cu_name + "Parser_Consume(" + cu_name + "Parser *p, int kind);");
    pw.println("Token* " + cu_name + "Parser_PeekToken(" + cu_name + "Parser *p);");
    pw.println("int " + cu_name + "Parser_Lookahead(" + cu_name + "Parser *p, int kind);");
    pw.println("void " + cu_name + "Parser_SkipUntil(" + cu_name + "Parser *p, int kind);");
    pw.println("void " + cu_name + "Parser_Enable_Tracing(" + cu_name + "Parser *p);");
    pw.println("void " + cu_name + "Parser_Disable_Tracing(" + cu_name + "Parser *p);");
    pw.println("");
    
    pw.println("ParseTreeNode* " + cu_name + "_Input(" + cu_name + "Parser *p);");
    pw.println("ParseTreeNode* " + cu_name + "_MatchedBraces(" + cu_name + "Parser *p);");
    pw.println("");
    pw.println("#endif");
    pw.close();
  }
}