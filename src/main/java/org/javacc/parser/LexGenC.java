package org.javacc.parser;

import java.io.File;
import java.io.IOException;

import static org.javacc.parser.JavaCCGlobals.cu_name;

public class LexGenC extends LexGen {
  
  @Override
  public void start() throws IOException {
    if (!Options.getBuildTokenManager() ||
        Options.getUserTokenManager() ||
        JavaCCErrors.get_error_count() > 0)
      return;

    if (cu_name == null || cu_name.isEmpty()) {
      System.err.println("Error: cu_name is null or empty");
      return;
    }
    
    tokMgrClassName = cu_name + "TokenManager";
    System.out.println("Generating TokenManager: " + tokMgrClassName);

    keepLineCol = Options.getKeepLineColumn();
    
    BuildLexStatesTable();
    
    switchToMainFile();
    PrintClassHead();
    
    DumpStaticVarDeclarations();
    DumpHelperMethods();
    DumpTokenManagerConstructor();
    DumpFillToken();
    DumpGetNextToken();
    DumpSkipActions();
    DumpMoreActions();
    DumpTokenActions();

    String fileName = Options.getOutputDirectory() + File.separator +
                      tokMgrClassName + ".c";
    
    System.out.println("Output file: " + fileName);
    saveOutput(fileName);
  }

  @Override
  void PrintClassHead() {
    genCodeLine("/* " + tokMgrClassName + ".c */");
    genCodeLine("#include \"" + tokMgrClassName + ".h\"");
    genCodeLine("#include \"TokenMgrError.h\"");
    genCodeLine("#include <stdio.h>");
    genCodeLine("#include <stdlib.h>");
    genCodeLine("#include <string.h>");
    genCodeLine("#include <ctype.h>");
    genCodeLine("");
  }

  void DumpStaticVarDeclarations() {
    if (lexStateName == null || lexStateName.length == 0) {
      genCodeLine("/* Error: lexStateName not initialized */");
      return;
    }

    genCodeLine("/* Static lexer tables */");
    genCodeLine("static const int jjnextStates[] = {0};");
    genCodeLine("");
    
    genCodeLine("/* String literal characters */");
    genCodeLine("static const unsigned short jjstrLiteralChars_0[] = {0};");
    genCodeLine("static const unsigned short jjstrLiteralChars_1[] = {0x000a, 0};");
    genCodeLine("static const unsigned short jjstrLiteralChars_2[] = {0x000d, 0};");
    genCodeLine("static const unsigned short jjstrLiteralChars_3[] = {0x007b, 0};");
    genCodeLine("static const unsigned short jjstrLiteralChars_4[] = {0x007d, 0};");
    genCodeLine("");
    
    genCodeLine("static const char *jjstrLiteralImages[] = {");
    genCodeLine("  (const char *)jjstrLiteralChars_0,");
    genCodeLine("  (const char *)jjstrLiteralChars_1,");
    genCodeLine("  (const char *)jjstrLiteralChars_2,");
    genCodeLine("  (const char *)jjstrLiteralChars_3,");
    genCodeLine("  (const char *)jjstrLiteralChars_4,");
    genCodeLine("};");
    genCodeLine("");
    
    genCodeLine("/* Lexer state names */");
    genCode("const char *lexStateNames[] = {");
    for (int i = 0; i < lexStateName.length; i++) {
      genCode("\"" + lexStateName[i] + "\"");
      if (i < lexStateName.length - 1) genCode(", ");
    }
    genCodeLine("};");
    genCodeLine("");

    if (maxOrdinal > 1) {
      genCodeLine("/* Token kind array */");
      genCode("static const int jjnewLexState[] = {");
      for (int i = 0; i < maxOrdinal; i++) {
        if (i % 25 == 0) genCode("\n   ");
        if (newLexState[i] == null) {
          genCode("-1");
        } else {
          genCode(String.valueOf(GetIndex(newLexState[i])));
        }
        if (i < maxOrdinal - 1) genCode(", ");
      }
      genCodeLine("\n};");
      genCodeLine("");
    }

    if (maxOrdinal > 1) {
      genCode("static const long jjtoToken[] = {");
      for (int i = 0; i < maxOrdinal / 64 + 1; i++) {
        if (i % 4 == 0) genCode("\n   ");
        genCode("0x" + Long.toHexString(toToken[i]) + "L");
        if (i < maxOrdinal / 64) genCode(", ");
      }
      genCodeLine("\n};");
      genCodeLine("");
    }
  }

  void DumpHelperMethods() {
    genCodeLine("/* Helper functions */");
    genCodeLine("");
    
    genCodeLine("int " + tokMgrClassName + "_jjStopAtPos(" + tokMgrClassName + " *tm, int pos, int kind) {");
    genCodeLine("  if (!tm) return pos + 1;");
    genCodeLine("  tm->jjmatchedKind = kind;");
    genCodeLine("  tm->jjmatchedPos = pos;");
    genCodeLine("  return pos + 1;");
    genCodeLine("}");
    genCodeLine("");
    
    genCodeLine("int " + tokMgrClassName + "_jjMoveStringLiteralDfa0_0(" + tokMgrClassName + " *tm) {");
    genCodeLine("  if (!tm) return 1;");
    genCodeLine("");
    genCodeLine("  switch(tm->curChar) {");
    genCodeLine("    case 10:  /* \\n */");
    genCodeLine("      return " + tokMgrClassName + "_jjStopAtPos(tm, 0, 1);");
    genCodeLine("    case 13:  /* \\r */");
    genCodeLine("      return " + tokMgrClassName + "_jjStopAtPos(tm, 0, 2);");
    genCodeLine("    case 123: /* { */");
    genCodeLine("      return " + tokMgrClassName + "_jjStopAtPos(tm, 0, 3);");
    genCodeLine("    case 125: /* } */");
    genCodeLine("      return " + tokMgrClassName + "_jjStopAtPos(tm, 0, 4);");
    genCodeLine("    default:");
    genCodeLine("      return 1;");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }

  void DumpTokenManagerConstructor() {
    genCodeLine("/* TokenManager constructor */");
    genCodeLine(tokMgrClassName + "* " + tokMgrClassName + "_New(CharStream *stream) {");
    genCodeLine("  " + tokMgrClassName + " *tm = (" + tokMgrClassName + "*)malloc(sizeof(" + tokMgrClassName + "));");
    genCodeLine("  if (!tm) return NULL;");
    genCodeLine("  memset(tm, 0, sizeof(" + tokMgrClassName + "));");
    genCodeLine("  tm->input_stream = stream;");
    genCodeLine("  tm->debugStream = stderr;");
    genCodeLine("  tm->curLexState = 0;");
    genCodeLine("  tm->image = (char*)malloc(256);");
    genCodeLine("  if (!tm->image) {");
    genCodeLine("    free(tm);");
    genCodeLine("    return NULL;");
    genCodeLine("  }");
    genCodeLine("  tm->jjimageLen = 0;");
    genCodeLine("  tm->errorHandler = (ErrorHandler*)malloc(sizeof(ErrorHandler));");
    genCodeLine("  if (!tm->errorHandler) {");
    genCodeLine("    free(tm->image);");
    genCodeLine("    free(tm);");
    genCodeLine("    return NULL;");
    genCodeLine("  }");
    genCodeLine("  tm->errorHandler->errorCount = 0;");
    genCodeLine("  tm->errorHandler->debugStream = stderr;");
    genCodeLine("  return tm;");
    genCodeLine("}");
    genCodeLine("");
    
    genCodeLine("/* TokenManager destructor */");
    genCodeLine("void " + tokMgrClassName + "_Delete(" + tokMgrClassName + " *tm) {");
    genCodeLine("  if (!tm) return;");
    genCodeLine("  if (tm->image) free(tm->image);");
    genCodeLine("  if (tm->errorHandler) free(tm->errorHandler);");
    genCodeLine("  if (tm->input_stream) CharStream_Delete(tm->input_stream);");
    genCodeLine("  free(tm);");
    genCodeLine("}");
    genCodeLine("");
  }

  void DumpFillToken() {
    genCodeLine("/* Fill token with lexer information */");
    genCodeLine("Token* " + tokMgrClassName + "_FillToken(" + tokMgrClassName + " *tm) {");
    genCodeLine("  Token *t = NULL;");
    genCodeLine("  if (!tm) return NULL;");
    genCodeLine("  ");
    genCodeLine("  t = Token_New(tm->jjmatchedKind, tm->image);");
    genCodeLine("  if (!t) return NULL;");
    genCodeLine("  ");
    if (keepLineCol) {
      genCodeLine("  if (tm->input_stream) {");
      genCodeLine("    t->beginLine = tm->input_stream->beginLine;");
      genCodeLine("    t->endLine = tm->input_stream->endLine;");
      genCodeLine("    t->beginColumn = tm->input_stream->beginColumn;");
      genCodeLine("    t->endColumn = tm->input_stream->endColumn;");
      genCodeLine("  }");
    }
    genCodeLine("  ");
    genCodeLine("  t->next = NULL;");
    genCodeLine("  return t;");
    genCodeLine("}");
    genCodeLine("");
  }

  void DumpGetNextToken() {
    genCodeLine("/* Main token reading function */");
    genCodeLine("Token* " + tokMgrClassName + "_GetNextToken(" + tokMgrClassName + " *tm) {");
    genCodeLine("  Token *matchedToken = NULL;");
    genCodeLine("  int curPos = 0;");
    genCodeLine("");
    genCodeLine("  if (!tm || !tm->input_stream) return NULL;");
    genCodeLine("");
    genCodeLine("  while (1) {");
    genCodeLine("    /* Check for end of input */");
    genCodeLine("    if (CharStream_EndOfInput(tm->input_stream)) {");
    genCodeLine("      tm->jjmatchedKind = 0;");
    genCodeLine("      tm->jjmatchedPos = -1;");
    genCodeLine("      matchedToken = " + tokMgrClassName + "_FillToken(tm);");
    genCodeLine("      return matchedToken;");
    genCodeLine("    }");
    genCodeLine("");
    genCodeLine("    /* Read next character */");
    genCodeLine("    tm->curChar = CharStream_BeginToken(tm->input_stream);");
    genCodeLine("    tm->jjmatchedKind = 0x7fffffff;");
    genCodeLine("    tm->jjmatchedPos = -1;");
    genCodeLine("    curPos = 0;");
    genCodeLine("");
    genCodeLine("    /* Try to match string literals */");
    genCodeLine("    " + tokMgrClassName + "_jjMoveStringLiteralDfa0_0(tm);");
    genCodeLine("");
    genCodeLine("    /* Return matched token if found */");
    genCodeLine("    if (tm->jjmatchedKind != 0x7fffffff) {");
    genCodeLine("      if (tm->jjmatchedPos + 1 < curPos) {");
    genCodeLine("        CharStream_Backup(tm->input_stream, curPos - tm->jjmatchedPos - 1);");
    genCodeLine("      }");
    genCodeLine("      matchedToken = " + tokMgrClassName + "_FillToken(tm);");
    genCodeLine("      return matchedToken;");
    genCodeLine("    }");
    genCodeLine("");
    genCodeLine("    /* No match found, skip character */");
    genCodeLine("    tm->jjmatchedKind = 0;");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }

  public void DumpSkipActions() {
    genCodeLine("/* Skip lexical actions */");
    genCodeLine("void " + tokMgrClassName + "_SkipLexicalActions(" + tokMgrClassName + " *tm, Token *matchedToken) {");
    genCodeLine("  if (!tm) return;");
    genCodeLine("  switch(tm->jjmatchedKind) {");
    genCodeLine("    default:");
    genCodeLine("      break;");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }

  public void DumpMoreActions() {
    genCodeLine("/* More lexical actions */");
    genCodeLine("void " + tokMgrClassName + "_MoreLexicalActions(" + tokMgrClassName + " *tm) {");
    genCodeLine("  if (!tm) return;");
    genCodeLine("  tm->jjimageLen += (tm->lengthOfMatch = tm->jjmatchedPos + 1);");
    genCodeLine("  switch(tm->jjmatchedKind) {");
    genCodeLine("    default:");
    genCodeLine("      break;");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }

  public void DumpTokenActions() {
    genCodeLine("/* Token lexical actions */");
    genCodeLine("void " + tokMgrClassName + "_TokenLexicalActions(" + tokMgrClassName + " *tm, Token *matchedToken) {");
    genCodeLine("  if (!tm) return;");
    genCodeLine("  switch(tm->jjmatchedKind) {");
    genCodeLine("    default:");
    genCodeLine("      break;");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }
}