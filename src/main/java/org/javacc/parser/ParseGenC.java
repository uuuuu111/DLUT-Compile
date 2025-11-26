package org.javacc.parser;

import static org.javacc.parser.JavaCCGlobals.cu_from_insertion_point_2;
import static org.javacc.parser.JavaCCGlobals.cu_name;
import static org.javacc.parser.JavaCCGlobals.cu_to_insertion_point_2;
import static org.javacc.parser.JavaCCGlobals.getFileExtension;
import static org.javacc.parser.JavaCCGlobals.jj2index;
import static org.javacc.parser.JavaCCGlobals.jjtreeGenerated;
import static org.javacc.parser.JavaCCGlobals.lookaheadNeeded;
import static org.javacc.parser.JavaCCGlobals.maskVals;
import static org.javacc.parser.JavaCCGlobals.maskindex;
import static org.javacc.parser.JavaCCGlobals.tokenCount;
import static org.javacc.parser.JavaCCGlobals.toolName;
import static org.javacc.parser.JavaCCGlobals.toolNames;

import java.io.File;
import java.util.ArrayList;
import java.util.Iterator;
import java.util.List;

/**
 * Generate C parser.
 */
public class ParseGenC extends ParseGen {

  public void start() throws MetaParseException {
    Token t = null;

    if (JavaCCErrors.get_error_count() != 0) throw new MetaParseException();

    List<String> tn = new ArrayList<String>(toolNames);
    tn.add(toolName);
    
    switchToMainFile();

    // 标准C头文件
    genCodeLine("#include <stdio.h>");
    genCodeLine("#include <stdlib.h>");
    genCodeLine("#include <string.h>");
    genCodeLine("#include \"JavaCC.h\"");
    genCodeLine("#include \"CharStream.h\"");
    genCodeLine("#include \"Token.h\"");
    genCodeLine("#include \"TokenManager.h\"");
    genCodeLine("#include \"" + cu_name + "Constants.h\"");
    
    if (jjtreeGenerated) {
      genCodeLine("#include \"JJT" + cu_name + "State.h\"");
    }
    
    genCodeLine("#include \"ErrorHandler.h\"");
    genCodeLine("");

    // JJCalls结构体 - C风格
    genCodeLine("typedef struct JJCalls {");
    genCodeLine("  int gen;");
    genCodeLine("  int arg;");
    genCodeLine("  struct JJCalls* next;");
    genCodeLine("  Token* first;");
    genCodeLine("} JJCalls;");
    genCodeLine("");

    // 解析器结构体
    genCodeLine("typedef struct " + cu_name + " {");
    genCodeLine("  TokenManager *token_source;");
    genCodeLine("  CharStream *jj_input_stream;");
    genCodeLine("  Token *token;");
    genCodeLine("  Token *jj_nt;");
    genCodeLine("  int jj_ntk;");
    genCodeLine("  JJCalls jj_2_rtns[" + (jj2index + 1) + "];");
    genCodeLine("  int jj_rescan;");
    genCodeLine("  int jj_gc;");
    genCodeLine("  Token *jj_scanpos, *jj_lastpos;");
    genCodeLine("  int jj_la;");
    genCodeLine("  int jj_lookingAhead;");
    genCodeLine("  int jj_semLA;");
    genCodeLine("  int jj_gen;");
    genCodeLine("  int jj_la1[" + (maskindex + 1) + "];");
    genCodeLine("  ErrorHandler *errorHandler;");
    genCodeLine("  int hasError;");
    genCodeLine("  Token *head;");
    genCodeLine("  int jj_kind;");
    genCodeLine("  int indent;");
    genCodeLine("  int trace;");
    genCodeLine("  int jj_done;");
    
    if (Options.getDepthLimit() > 0) {
      genCodeLine("  int jj_depth;");
      genCodeLine("  int jj_depth_error;");
    }
    
    if (!Options.getStackLimit().equals("")) {
      genCodeLine("  size_t jj_stack_limit;");
      genCodeLine("  void* jj_stack_base;");
      genCodeLine("  int jj_stack_error;");
    }
    
    genCodeLine("} " + cu_name + ";");
    genCodeLine("");

    int tokenMaskSize = (tokenCount - 1) / 32 + 1;
    if (Options.getErrorReporting() && tokenMaskSize > 0) {
      for (int i = 0; i < tokenMaskSize; i++) {
        if (maskVals.size() > 0) {
          genCodeLine("unsigned int jj_la1_" + i + "[] = {");
          for (Iterator<?> it = maskVals.iterator(); it.hasNext();) {
            int[] tokenMask = (int[])(it.next());
            genCode("0x" + Integer.toHexString(tokenMask[i]) + ",");
          }
          genCodeLine("};");
        }
      }
    }

    // 初始化函数
    genCodeLine(cu_name + "* " + cu_name + "_New(TokenManager *tokenManager) {");
    genCodeLine("  " + cu_name + " *parser = (" + cu_name + "*)malloc(sizeof(" + cu_name + "));");
    genCodeLine("  if (!parser) return NULL;");
    genCodeLine("  memset(parser, 0, sizeof(" + cu_name + "));");
    genCodeLine("  parser->token_source = tokenManager;");
    genCodeLine("  parser->head = parser->token = (Token*)malloc(sizeof(Token));");
    genCodeLine("  memset(parser->token, 0, sizeof(Token));");
    genCodeLine("  parser->token->kind = 0;");
    genCodeLine("  parser->token->next = NULL;");
    genCodeLine("  parser->errorHandler = (ErrorHandler*)malloc(sizeof(ErrorHandler));");
    genCodeLine("  parser->trace = " + (Options.getDebugParser() ? 1 : 0) + ";");
    if (Options.getCacheTokens()) {
      genCodeLine("  parser->token->next = parser->jj_nt = tokenManager->getNextToken(tokenManager);");
    } else {
      genCodeLine("  parser->jj_ntk = -1;");
    }
    genCodeLine("  return parser;");
    genCodeLine("}");
    genCodeLine("");

    // 清理函数
    genCodeLine("void " + cu_name + "_Delete(" + cu_name + " *parser) {");
    genCodeLine("  if (!parser) return;");
    genCodeLine("  if (parser->head) {");
    genCodeLine("    Token *t = parser->head;");
    genCodeLine("    while (t) {");
    genCodeLine("      Token *next = t->next;");
    genCodeLine("      free(t);");
    genCodeLine("      t = next;");
    genCodeLine("    }");
    genCodeLine("  }");
    genCodeLine("  if (parser->errorHandler) {");
    genCodeLine("    free(parser->errorHandler);");
    genCodeLine("  }");
    genCodeLine("  free(parser);");
    genCodeLine("}");
    genCodeLine("");

    // 消费token函数
    genCodeLine("Token* " + cu_name + "_jj_consume_token(" + cu_name + " *parser, int kind) {");
    if (Options.getCacheTokens()) {
      genCodeLine("  Token *oldToken = parser->token;");
      genCodeLine("  if ((parser->token = parser->jj_nt)->next != NULL)");
      genCodeLine("    parser->jj_nt = parser->jj_nt->next;");
      genCodeLine("  else");
      genCodeLine("    parser->jj_nt = parser->jj_nt->next = parser->token_source->getNextToken(parser->token_source);");
    } else {
      genCodeLine("  Token *oldToken;");
      genCodeLine("  if ((oldToken = parser->token)->next != NULL)");
      genCodeLine("    parser->token = parser->token->next;");
      genCodeLine("  else");
      genCodeLine("    parser->token = parser->token->next = parser->token_source->getNextToken(parser->token_source);");
      genCodeLine("  parser->jj_ntk = -1;");
    }
    genCodeLine("  if (parser->token->kind == kind) {");
    if (Options.getErrorReporting()) {
      genCodeLine("    parser->jj_gen++;");
    }
    if (Options.getDebugParser()) {
      genCodeLine("    /* trace_token */");
    }
    genCodeLine("    return parser->token;");
    genCodeLine("  }");
    if (Options.getCacheTokens()) {
      genCodeLine("  parser->jj_nt = parser->token;");
    }
    genCodeLine("  parser->token = oldToken;");
    genCodeLine("  parser->hasError = 1;");
    genCodeLine("  return parser->token;");
    genCodeLine("}");
    genCodeLine("");

    // 获取下一个token
    genCodeLine("Token* " + cu_name + "_getNextToken(" + cu_name + " *parser) {");
    if (Options.getCacheTokens()) {
      genCodeLine("  if ((parser->token = parser->jj_nt)->next != NULL)");
      genCodeLine("    parser->jj_nt = parser->jj_nt->next;");
      genCodeLine("  else");
      genCodeLine("    parser->jj_nt = parser->jj_nt->next = parser->token_source->getNextToken(parser->token_source);");
    } else {
      genCodeLine("  if (parser->token->next != NULL)");
      genCodeLine("    parser->token = parser->token->next;");
      genCodeLine("  else");
      genCodeLine("    parser->token = parser->token->next = parser->token_source->getNextToken(parser->token_source);");
      genCodeLine("  parser->jj_ntk = -1;");
    }
    if (Options.getErrorReporting()) {
      genCodeLine("  parser->jj_gen++;");
    }
    genCodeLine("  return parser->token;");
    genCodeLine("}");
    genCodeLine("");

    // 获取指定位置的token
    genCodeLine("Token* " + cu_name + "_getToken(" + cu_name + " *parser, int index) {");
    genCodeLine("  Token *t = parser->token;");
    genCodeLine("  for (int i = 0; i < index; i++) {");
    genCodeLine("    if (t->next != NULL)");
    genCodeLine("      t = t->next;");
    genCodeLine("    else");
    genCodeLine("      t = t->next = parser->token_source->getNextToken(parser->token_source);");
    genCodeLine("  }");
    genCodeLine("  return t;");
    genCodeLine("}");
    genCodeLine("");

    // 追踪函数
    if (Options.getDebugParser()) {
      genCodeLine("void " + cu_name + "_enable_tracing(" + cu_name + " *parser) {");
      genCodeLine("  parser->trace = 1;");
      genCodeLine("}");
      genCodeLine("");

      genCodeLine("void " + cu_name + "_disable_tracing(" + cu_name + " *parser) {");
      genCodeLine("  parser->trace = 0;");
      genCodeLine("}");
      genCodeLine("");
    }

    // 解析错误函数
    genCodeLine("void " + cu_name + "_parseError(" + cu_name + " *parser) {");
    genCodeLine("  fprintf(stderr, \"Parse error at token\\n\");");
    genCodeLine("}");
    genCodeLine("");

    new ParseEngine().build(this);

    saveOutput(Options.getOutputDirectory() + File.separator + cu_name + ".c");
  }

  public static void reInit() {
    lookaheadNeeded = false;
  }
}
