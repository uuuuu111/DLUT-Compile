package org.javacc.parser;

import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Iterator;
import java.util.List;

import static org.javacc.parser.JavaCCGlobals.actForEof;
import static org.javacc.parser.JavaCCGlobals.cu_name;
import static org.javacc.parser.JavaCCGlobals.lexstate_I2S;
import static org.javacc.parser.JavaCCGlobals.nextStateForEof;
import static org.javacc.parser.JavaCCGlobals.rexprlist;
import static org.javacc.parser.JavaCCGlobals.toolName;
import static org.javacc.parser.JavaCCGlobals.toolNames;

/**
 * Generate C lexer.
 */
public class LexGenC extends LexGen {
  
  @Override
  void PrintClassHead() {
    int i, j;

    List<String> tn = new ArrayList<String>(toolNames);
    tn.add(toolName);

    switchToMainFile();

    // C标准头文件
    genCodeLine("#include <stdio.h>");
    genCodeLine("#include <stdlib.h>");
    genCodeLine("#include <string.h>");
    genCodeLine("#include \"JavaCC.h\"");
    genCodeLine("#include \"CharStream.h\"");
    genCodeLine("#include \"Token.h\"");
    genCodeLine("#include \"ErrorHandler.h\"");
    // genCodeLine("#include \"TokenManager.h\"");
    genCodeLine("#include \"" + cu_name + "Constants.h\"");
    genCodeLine("");

    // TokenManager结构体 - C风格
    genCodeLine("typedef struct " + tokMgrClassName + " {");
    genCodeLine("  CharStream *input_stream;");
    genCodeLine("  FILE *debugStream;");
    genCodeLine("  int curLexState;");
    genCodeLine("  int jjnewStateCnt;");
    genCodeLine("  int jjround;");
    genCodeLine("  int jjmatchedPos;");
    genCodeLine("  int jjmatchedKind;");
    genCodeLine("  char curChar;");
    genCodeLine("  char *image;");
    genCodeLine("  int jjimageLen;");
    genCodeLine("  int lengthOfMatch;");
    genCodeLine("} " + tokMgrClassName + ";");
    genCodeLine("");

    // 初始化函数
    genCodeLine(tokMgrClassName + "* " + tokMgrClassName + "_New(CharStream *stream) {");
    genCodeLine("  " + tokMgrClassName + " *tm = (" + tokMgrClassName + "*)malloc(sizeof(" + tokMgrClassName + "));");
    genCodeLine("  if (!tm) return NULL;");
    genCodeLine("  memset(tm, 0, sizeof(" + tokMgrClassName + "));");
    genCodeLine("  tm->input_stream = stream;");
    genCodeLine("  tm->debugStream = stderr;");
    genCodeLine("  tm->curLexState = " + defaultLexState + ";");
    genCodeLine("  tm->image = (char*)malloc(256);");
    genCodeLine("  tm->jjimageLen = 0;");
    genCodeLine("  return tm;");
    genCodeLine("}");
    genCodeLine("");

    // 清理函数
    genCodeLine("void " + tokMgrClassName + "_Delete(" + tokMgrClassName + " *tm) {");
    genCodeLine("  if (!tm) return;");
    genCodeLine("  if (tm->image) free(tm->image);");
    genCodeLine("  free(tm);");
    genCodeLine("}");
    genCodeLine("");
  }

  void DumpDebugMethods() throws IOException {
    writeTemplate("/templates/c/DumpDebugMethods.template",
          "maxOrdinal", maxOrdinal,
          "stateSetSize", stateSetSize);
  }

  static void BuildLexStatesTable() {
    Iterator<TokenProduction> it = rexprlist.iterator();
    TokenProduction tp;
    int i;

    String[] tmpLexStateName = new String[lexstate_I2S.size()];
    while (it.hasNext()) {
      tp = it.next();
      List<RegExprSpec> respecs = tp.respecs;
      List<TokenProduction> tps;

      for (i = 0; i < tp.lexStates.length; i++) {
        if ((tps = (List<TokenProduction>)allTpsForState.get(tp.lexStates[i])) == null) {
          tmpLexStateName[maxLexStates++] = tp.lexStates[i];
          allTpsForState.put(tp.lexStates[i], tps = new ArrayList());
        }
        tps.add(tp);
      }

      if (respecs == null || respecs.size() == 0)
        continue;

      RegularExpression re;
      for (i = 0; i < respecs.size(); i++)
        if (maxOrdinal <= (re = ((RegExprSpec)respecs.get(i)).rexp).ordinal)
          maxOrdinal = re.ordinal + 1;
    }

    kinds = new int[maxOrdinal];
    toSkip = new long[maxOrdinal / 64 + 1];
    toSpecial = new long[maxOrdinal / 64 + 1];
    toMore = new long[maxOrdinal / 64 + 1];
    toToken = new long[maxOrdinal / 64 + 1];
    toToken[0] = 1L;
    actions = new Action[maxOrdinal];
    actions[0] = actForEof;
    hasTokenActions = actForEof != null;
    initStates = new Hashtable();
    canMatchAnyChar = new int[maxLexStates];
    canLoop = new boolean[maxLexStates];
    stateHasActions = new boolean[maxLexStates];
    lexStateName = new String[maxLexStates];
    singlesToSkip = new NfaState[maxLexStates];
    System.arraycopy(tmpLexStateName, 0, lexStateName, 0, maxLexStates);

    for (i = 0; i < maxLexStates; i++)
      canMatchAnyChar[i] = -1;

    hasNfa = new boolean[maxLexStates];
    mixed = new boolean[maxLexStates];
    maxLongsReqd = new int[maxLexStates];
    initMatch = new int[maxLexStates];
    newLexState = new String[maxOrdinal];
    newLexState[0] = nextStateForEof;
    hasEmptyMatch = false;
    lexStates = new int[maxOrdinal];
    ignoreCase = new boolean[maxOrdinal];
    rexprs = new RegularExpression[maxOrdinal];
    RStringLiteral.allImages = new String[maxOrdinal];
    canReachOnMore = new boolean[maxLexStates];
  }

  static int GetIndex(String name) {
    for (int i = 0; i < lexStateName.length; i++)
      if (lexStateName[i] != null && lexStateName[i].equals(name))
        return i;
    throw new Error();
  }

  public static void AddCharToSkip(char c, int kind) {
    singlesToSkip[lexStateIndex].AddChar(c);
    singlesToSkip[lexStateIndex].kind = kind;
  }

  public void start() throws IOException {
    if (!Options.getBuildTokenManager() ||
        Options.getUserTokenManager() ||
        JavaCCErrors.get_error_count() > 0)
      return;

    keepLineCol = Options.getKeepLineColumn();
    List choices = new ArrayList();
    Enumeration e;
    TokenProduction tp;
    int i, j;

    staticString = (Options.getStatic() ? "static " : "");
    tokMgrClassName = cu_name + "TokenManager";

    PrintClassHead();
    BuildLexStatesTable();

    e = allTpsForState.keys();
    boolean ignoring = false;

    while (e.hasMoreElements()) {
      NfaState.ReInit();
      RStringLiteral.ReInit();

      String key = (String)e.nextElement();

      lexStateIndex = GetIndex(key);
      lexStateSuffix = "_" + lexStateIndex;
      List<TokenProduction> allTps = (List<TokenProduction>)allTpsForState.get(key);
      initStates.put(key, initialState = new NfaState());
      ignoring = false;

      singlesToSkip[lexStateIndex] = new NfaState();
      singlesToSkip[lexStateIndex].dummy = true;

      if (key.equals("DEFAULT"))
        defaultLexState = lexStateIndex;

      for (i = 0; i < allTps.size(); i++) {
        tp = (TokenProduction)allTps.get(i);
        int kind = tp.kind;
        boolean ignore = tp.ignoreCase;
        List<RegExprSpec> rexps = tp.respecs;

        if (i == 0)
          ignoring = ignore;

        for (j = 0; j < rexps.size(); j++) {
          RegExprSpec respec = (RegExprSpec)rexps.get(j);
          curRE = respec.rexp;

          rexprs[curKind = curRE.ordinal] = curRE;
          lexStates[curRE.ordinal] = lexStateIndex;
          ignoreCase[curRE.ordinal] = ignore;

          if (curRE.private_rexp) {
            kinds[curRE.ordinal] = -1;
            continue;
          }

          if (curRE instanceof RStringLiteral &&
              !((RStringLiteral)curRE).image.equals("")) {
            ((RStringLiteral)curRE).GenerateDfa(this, curRE.ordinal);
            if (i != 0 && !mixed[lexStateIndex] && ignoring != ignore)
              mixed[lexStateIndex] = true;
          } else if (curRE.CanMatchAnyChar()) {
            if (canMatchAnyChar[lexStateIndex] == -1 ||
                canMatchAnyChar[lexStateIndex] > curRE.ordinal)
              canMatchAnyChar[lexStateIndex] = curRE.ordinal;
          } else {
            Nfa temp;

            if (curRE instanceof RChoice)
              choices.add(curRE);

            temp = curRE.GenerateNfa(ignore);
            temp.end.isFinal = true;
            temp.end.kind = curRE.ordinal;
            initialState.AddMove(temp.start);
          }

          if (kinds.length < curRE.ordinal) {
            int[] tmp = new int[curRE.ordinal + 1];
            System.arraycopy(kinds, 0, tmp, 0, kinds.length);
            kinds = tmp;
          }

          kinds[curRE.ordinal] = kind;

          if (respec.nextState != null &&
              !respec.nextState.equals(lexStateName[lexStateIndex]))
            newLexState[curRE.ordinal] = respec.nextState;

          if (respec.act != null && respec.act.getActionTokens() != null &&
              respec.act.getActionTokens().size() > 0)
            actions[curRE.ordinal] = respec.act;

          switch(kind) {
          case TokenProduction.SPECIAL :
            hasSkipActions |= (actions[curRE.ordinal] != null) ||
            (newLexState[curRE.ordinal] != null);
            hasSpecial = true;
            toSpecial[curRE.ordinal / 64] |= 1L << (curRE.ordinal % 64);
            toSkip[curRE.ordinal / 64] |= 1L << (curRE.ordinal % 64);
            break;
          case TokenProduction.SKIP :
            hasSkipActions |= (actions[curRE.ordinal] != null);
            hasSkip = true;
            toSkip[curRE.ordinal / 64] |= 1L << (curRE.ordinal % 64);
            break;
          case TokenProduction.MORE :
            hasMoreActions |= (actions[curRE.ordinal] != null);
            hasMore = true;
            toMore[curRE.ordinal / 64] |= 1L << (curRE.ordinal % 64);

            if (newLexState[curRE.ordinal] != null)
              canReachOnMore[GetIndex(newLexState[curRE.ordinal])] = true;
            else
              canReachOnMore[lexStateIndex] = true;
            break;
          case TokenProduction.TOKEN :
            hasTokenActions |= (actions[curRE.ordinal] != null);
            toToken[curRE.ordinal / 64] |= 1L << (curRE.ordinal % 64);
            break;
          }
        }
      }

      NfaState.ComputeClosures();

      for (i = 0; i < initialState.epsilonMoves.size(); i++)
        ((NfaState)initialState.epsilonMoves.elementAt(i)).GenerateCode();

      hasNfa[lexStateIndex] = (NfaState.generatedStates != 0);
      if (hasNfa[lexStateIndex]) {
        initialState.GenerateCode();
        initialState.GenerateInitMoves(this);
      }

      if (initialState.kind != Integer.MAX_VALUE && initialState.kind != 0) {
        if ((toSkip[initialState.kind / 64] & (1L << initialState.kind)) != 0L ||
            (toSpecial[initialState.kind / 64] & (1L << initialState.kind)) != 0L)
          hasSkipActions = true;
        else if ((toMore[initialState.kind / 64] & (1L << initialState.kind)) != 0L)
          hasMoreActions = true;
        else
          hasTokenActions = true;

        if (initMatch[lexStateIndex] == 0 ||
            initMatch[lexStateIndex] > initialState.kind) {
          initMatch[lexStateIndex] = initialState.kind;
          hasEmptyMatch = true;
        }
      } else if (initMatch[lexStateIndex] == 0)
        initMatch[lexStateIndex] = Integer.MAX_VALUE;

      RStringLiteral.FillSubString();

      if (hasNfa[lexStateIndex] && !mixed[lexStateIndex])
        RStringLiteral.GenerateNfaStartStates(this, initialState);

      RStringLiteral.DumpDfaCode(this);

      if (hasNfa[lexStateIndex])
        NfaState.DumpMoveNfa(this);

      if (stateSetSize < NfaState.generatedStates)
        stateSetSize = NfaState.generatedStates;
    }

    for (i = 0; i < choices.size(); i++)
      ((RChoice)choices.get(i)).CheckUnmatchability();

    NfaState.DumpStateSets(this);
    CheckEmptyStringMatch();
    NfaState.DumpNonAsciiMoveMethods(this);
    RStringLiteral.DumpStrLiteralImages(this);
    DumpFillToken();
    DumpGetNextToken();

    if (Options.getDebugTokenManager()) {
      NfaState.DumpStatesForKind(this);
      DumpDebugMethods();
    }

    if (hasLoop) {
      genCodeLine("static int jjemptyLineNo[" + maxLexStates + "];");
      genCodeLine("static int jjemptyColNo[" + maxLexStates + "];");
      genCodeLine("static int jjbeenHere[" + maxLexStates + "];");
    }

    if (hasSkipActions)
      DumpSkipActions();
    if (hasMoreActions)
      DumpMoreActions();
    if (hasTokenActions)
      DumpTokenActions();

    DumpStaticVarDeclarations();

    String fileName = Options.getOutputDirectory() + File.separator +
                      tokMgrClassName + ".c";
    saveOutput(fileName);
  }

  private void DumpStaticVarDeclarations() throws IOException {
    int i;

    genCodeLine("");
    genCodeLine("/* Lexer state names */");
    genCode("const char *lexStateNames[] = {");
    for (i = 0; i < lexStateName.length; i++) {
      genCode("\"" + lexStateName[i] + "\"");
      if (i < lexStateName.length - 1) genCode(", ");
    }
    genCodeLine("};");

    if (maxLexStates > 1) {
      genCodeLine("");
      genCodeLine("/* Lex State array */");
      genCode("const int jjnewLexState[] = {");
      for (i = 0; i < maxOrdinal; i++) {
        if (i % 25 == 0) genCode("\n   ");
        if (newLexState[i] == null)
          genCode("-1");
        else
          genCode(String.valueOf(GetIndex(newLexState[i])));
        if (i < maxOrdinal - 1) genCode(", ");
      }
      genCodeLine("\n};");
    }

    if (hasSkip || hasMore || hasSpecial) {
      genCode("const long jjtoToken[] = {");
      for (i = 0; i < maxOrdinal / 64 + 1; i++) {
        if (i % 4 == 0) genCode("\n   ");
        genCode("0x" + Long.toHexString(toToken[i]) + "L");
        if (i < maxOrdinal / 64) genCode(", ");
      }
      genCodeLine("\n};");
    }

    if (hasSkip || hasSpecial) {
      genCode("const long jjtoSkip[] = {");
      for (i = 0; i < maxOrdinal / 64 + 1; i++) {
        if (i % 4 == 0) genCode("\n   ");
        genCode("0x" + Long.toHexString(toSkip[i]) + "L");
        if (i < maxOrdinal / 64) genCode(", ");
      }
      genCodeLine("\n};");
    }

    if (hasSpecial) {
      genCode("const long jjtoSpecial[] = {");
      for (i = 0; i < maxOrdinal / 64 + 1; i++) {
        if (i % 4 == 0) genCode("\n   ");
        genCode("0x" + Long.toHexString(toSpecial[i]) + "L");
        if (i < maxOrdinal / 64) genCode(", ");
      }
      genCodeLine("\n};");
    }
  }

  void DumpFillToken() {
    genCodeLine("Token* " + tokMgrClassName + "_FillToken(" + tokMgrClassName + " *tm) {");
    genCodeLine("  Token *t = (Token*)malloc(sizeof(Token));");
    genCodeLine("  memset(t, 0, sizeof(Token));");
    genCodeLine("  t->kind = tm->jjmatchedKind;");
    genCodeLine("  t->image = (char*)malloc(strlen(tm->image) + 1);");
    genCodeLine("  strcpy(t->image, tm->image);");
    if (keepLineCol) {
      genCodeLine("  t->beginLine = tm->input_stream->beginLine;");
      genCodeLine("  t->endLine = tm->input_stream->endLine;");
      genCodeLine("  t->beginColumn = tm->input_stream->beginColumn;");
      genCodeLine("  t->endColumn = tm->input_stream->endColumn;");
    }
    genCodeLine("  t->next = NULL;");
    genCodeLine("  return t;");
    genCodeLine("}");
    genCodeLine("");
  }

  void DumpGetNextToken() {
    int i;

    genCodeLine("Token* " + tokMgrClassName + "_GetNextToken(" + tokMgrClassName + " *tm) {");
    genCodeLine("  Token *matchedToken = NULL;");
    genCodeLine("  int curPos = 0;");
    genCodeLine("");
    genCodeLine("  while (1) {");
    genCodeLine("    if (tm->input_stream->endOfInput) {");
    if (Options.getDebugTokenManager())
      genCodeLine("      fprintf(tm->debugStream, \"Returning EOF token\\n\");");
    genCodeLine("      tm->jjmatchedKind = 0;");
    genCodeLine("      tm->jjmatchedPos = -1;");
    genCodeLine("      matchedToken = " + tokMgrClassName + "_FillToken(tm);");
    genCodeLine("      return matchedToken;");
    genCodeLine("    }");
    genCodeLine("");
    genCodeLine("    tm->curChar = CharStream_BeginToken(tm->input_stream);");
    genCodeLine("");
    genCodeLine("    if (tm->jjmatchedPos != -1) {");
    genCodeLine("      tm->jjmatchedKind = 0x" + Integer.toHexString(Integer.MAX_VALUE) + ";");
    genCodeLine("    }");
    genCodeLine("");
    genCodeLine("    curPos = 0;");
    genCodeLine("    tm->jjmatchedPos = 0;");
    genCodeLine("    tm->jjmatchedKind = 0x" + Integer.toHexString(Integer.MAX_VALUE) + ";");
    genCodeLine("");
    genCodeLine("    if (tm->jjmatchedKind != 0x" + Integer.toHexString(Integer.MAX_VALUE) + ") {");
    genCodeLine("      if (tm->jjmatchedPos + 1 < curPos) {");
    genCodeLine("        CharStream_Backup(tm->input_stream, curPos - tm->jjmatchedPos - 1);");
    genCodeLine("      }");
    genCodeLine("      matchedToken = " + tokMgrClassName + "_FillToken(tm);");
    genCodeLine("      return matchedToken;");
    genCodeLine("    }");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }

  public void DumpSkipActions() {
    genCodeLine("void " + tokMgrClassName + "_SkipLexicalActions(" + tokMgrClassName + " *tm, Token *matchedToken) {");
    genCodeLine("  switch(tm->jjmatchedKind) {");
    genCodeLine("    default:");
    genCodeLine("      break;");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }

  public void DumpMoreActions() {
    genCodeLine("void " + tokMgrClassName + "_MoreLexicalActions(" + tokMgrClassName + " *tm) {");
    genCodeLine("  tm->jjimageLen += (tm->lengthOfMatch = tm->jjmatchedPos + 1);");
    genCodeLine("  switch(tm->jjmatchedKind) {");
    genCodeLine("    default:");
    genCodeLine("      break;");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }

  public void DumpTokenActions() {
    genCodeLine("void " + tokMgrClassName + "_TokenLexicalActions(" + tokMgrClassName + " *tm, Token *matchedToken) {");
    genCodeLine("  switch(tm->jjmatchedKind) {");
    genCodeLine("    default:");
    genCodeLine("      break;");
    genCodeLine("  }");
    genCodeLine("}");
    genCodeLine("");
  }
}