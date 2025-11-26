#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Token.h"
#include "CharStream.h"
#include "Simple2Constants.h"
#include "Simple2TokenManager.h"
#include "Simple2.h"

/* CharStream 的完整实现 */
typedef struct
{
    const char *input;
    int pos;
    int length;
    int beginLine;
    int beginColumn;
    int endLine;
    int endColumn;
    int endOfInput;
} CharStreamImpl;

CharStream *CharStream_Create(const char *input)
{
    CharStream *cs = (CharStream *)malloc(sizeof(CharStream));
    if (!cs)
        return NULL;

    cs->input = input;
    cs->pos = 0;
    cs->length = strlen(input);
    cs->beginLine = 1;
    cs->beginColumn = 0;
    cs->endLine = 1;
    cs->endColumn = 0;
    cs->endOfInput = 0;

    return cs;
}

char CharStream_BeginToken(CharStream *cs)
{
    if (cs->pos >= cs->length)
    {
        cs->endOfInput = 1;
        return '\0';
    }

    cs->beginLine = cs->endLine;
    cs->beginColumn = cs->endColumn;
    return cs->input[cs->pos];
}

char CharStream_ReadChar(CharStream *cs)
{
    if (cs->pos >= cs->length)
    {
        cs->endOfInput = 1;
        return '\0';
    }

    char ch = cs->input[cs->pos++];

    cs->endColumn++;
    if (ch == '\n')
    {
        cs->endLine++;
        cs->endColumn = 0;
    }
    else if (ch == '\r')
    {
        cs->endLine++;
        cs->endColumn = 0;
        if (cs->pos < cs->length && cs->input[cs->pos] == '\n')
        {
            cs->pos++;
        }
    }

    return ch;
}

int CharStream_EndOfInput(CharStream *cs)
{
    return cs->pos >= cs->length;
}

void CharStream_Backup(CharStream *cs, int amount)
{
    cs->pos -= amount;
    cs->endColumn -= amount;
}

void CharStream_Delete(CharStream *cs)
{
    if (cs)
        free(cs);
}

/* Token 操作函数 */
void Token_Print(Token *token)
{
    if (!token)
        return;

    printf("Token[kind=%d, image=\"", token->kind);
    if (token->image)
    {
        for (int i = 0; token->image[i] != '\0'; i++)
        {
            switch (token->image[i])
            {
            case '\n':
                printf("\\n");
                break;
            case '\r':
                printf("\\r");
                break;
            case '\t':
                printf("\\t");
                break;
            case '{':
                printf("{{");
                break;
            case '}':
                printf("}}");
                break;
            default:
                printf("%c", token->image[i]);
            }
        }
    }
    printf("\"]");
}

void Token_Delete(Token *token)
{
    if (!token)
        return;
    if (token->image)
        free(token->image);
    if (token->next)
        Token_Delete(token->next);
    free(token);
}

/* 简化的解析器实现 */
typedef struct
{
    Simple2TokenManager *tokenManager;
    Token *currentToken;
    int errorCount;
} Parser;

Parser *Parser_Create(CharStream *charStream)
{
    Parser *parser = (Parser *)malloc(sizeof(Parser));
    if (!parser)
        return NULL;

    parser->tokenManager = Simple2TokenManager_New(charStream);
    parser->currentToken = NULL;
    parser->errorCount = 0;

    return parser;
}

void Parser_Advance(Parser *parser)
{
    if (parser->currentToken)
    {
        Token_Delete(parser->currentToken);
    }
    parser->currentToken = Simple2TokenManager_GetNextToken(parser->tokenManager);
}

int Parser_ParseMatchedBraces(Parser *parser);

int Parser_ParseInput(Parser *parser)
{
    printf("    Parsing Input...\n");

    /* 第一次获取 token */
    Parser_Advance(parser);

    /* MatchedBraces() */
    if (!Parser_ParseMatchedBraces(parser))
    {
        parser->errorCount++;
        return 0;
    }

    /* <EOF> */
    if (!parser->currentToken || parser->currentToken->kind == 0)
    {
        printf("    Found EOF - Parse successful!\n");
        return 1;
    }

    printf("    ERROR: Expected EOF but found token kind=%d\n",
           parser->currentToken->kind);
    parser->errorCount++;
    return 0;
}

int Parser_ParseMatchedBraces(Parser *parser)
{
    printf("      Parsing MatchedBraces...\n");

    /* "{" */
    if (!parser->currentToken || parser->currentToken->kind != LBRACE)
    {
        printf("      ERROR: Expected '{' but found kind=%d\n",
               parser->currentToken ? parser->currentToken->kind : -1);
        parser->errorCount++;
        return 0;
    }
    printf("        Found '{'\n");
    Parser_Advance(parser);

    /* [ MatchedBraces() ] */
    if (parser->currentToken && parser->currentToken->kind == LBRACE)
    {
        if (!Parser_ParseMatchedBraces(parser))
        {
            return 0;
        }
    }

    /* "}" */
    if (!parser->currentToken || parser->currentToken->kind != RBRACE)
    {
        printf("      ERROR: Expected '}' but found kind=%d\n",
               parser->currentToken ? parser->currentToken->kind : -1);
        parser->errorCount++;
        return 0;
    }
    printf("        Found '}'\n");
    Parser_Advance(parser);

    return 1;
}

void Parser_Delete(Parser *parser)
{
    if (!parser)
        return;
    if (parser->currentToken)
        Token_Delete(parser->currentToken);
    if (parser->tokenManager)
        Simple2TokenManager_Delete(parser->tokenManager);
    free(parser);
}

/* 测试用例 */
typedef struct
{
    const char *input;
    const char *description;
    int shouldSucceed;
} TestCase;

int main(int argc, char *argv[])
{
    TestCase testCases[] = {
        /* 有效的输入 */
        {"{}", "Simple braces", 1},
        {"{{}}", "Nested braces", 1},
        {"{{{}}}", "Deeply nested braces", 1},
        {"{ }", "Braces with spaces", 1},
        {"{\t}", "Braces with tabs", 1},
        {"{  \t  }", "Braces with mixed whitespace", 1},
        {"{\n}", "Braces with newline", 1},
        {"{{{{{}}}}}", "Very deeply nested", 1},
        {"{ { } }", "Spaced nested", 1},

        /* 无效的输入 */
        {"{", "Unclosed brace", 0},
        {"}", "Unmatched closing brace", 0},
        {"}{", "Wrong order", 0},
        {"{}{}", "Multiple groups without nesting", 0},
        {"{ {", "Unclosed nested brace", 0},
        {"} }", "Extra closing braces", 0},
        {"{ } {", "Missing closing brace", 0},

        {NULL, NULL, 0}};

    printf("=====================================\n");
    printf("Simple2 Parser Test Suite\n");
    printf("=====================================\n\n");

    int totalTests = 0;
    int passedTests = 0;
    int failedTests = 0;

    for (int i = 0; testCases[i].input != NULL; i++)
    {
        totalTests++;

        printf("Test %d: %s\n", i + 1, testCases[i].description);
        printf("  Input: \"");

        /* 打印输入（转义特殊字符） */
        for (int j = 0; testCases[i].input[j] != '\0'; j++)
        {
            switch (testCases[i].input[j])
            {
            case '\n':
                printf("\\n");
                break;
            case '\r':
                printf("\\r");
                break;
            case '\t':
                printf("\\t");
                break;
            case ' ':
                printf("·");
                break;
            default:
                printf("%c", testCases[i].input[j]);
            }
        }
        printf("\"\n");

        /* 创建 CharStream */
        CharStream *charStream = CharStream_Create(testCases[i].input);
        if (!charStream)
        {
            printf("  ERROR: Failed to create CharStream\n");
            continue;
        }

        /* 创建解析器 */
        Parser *parser = Parser_Create(charStream);
        if (!parser)
        {
            printf("  ERROR: Failed to create Parser\n");
            CharStream_Delete(charStream);
            continue;
        }

        /* 执行解析 */
        int parseResult = Parser_ParseInput(parser);

        /* 检查结果 */
        int testPassed = (parseResult == testCases[i].shouldSucceed);

        if (testPassed)
        {
            printf("  Result: %s ✓ PASS\n",
                   parseResult ? "SUCCESS" : "FAILED (as expected)");
            passedTests++;
        }
        else
        {
            printf("  Result: %s ✗ FAIL (expected %s)\n",
                   parseResult ? "SUCCESS" : "FAILED",
                   testCases[i].shouldSucceed ? "SUCCESS" : "FAILURE");
            failedTests++;
        }

        /* 清理 */
        Parser_Delete(parser);
        CharStream_Delete(charStream);
        printf("\n");
    }

    /* 打印测试摘要 */
    printf("=====================================\n");
    printf("Test Summary\n");
    printf("=====================================\n");
    printf("Total Tests:  %d\n", totalTests);
    printf("Passed Tests: %d\n", passedTests);
    printf("Failed Tests: %d\n", failedTests);
    printf("Pass Rate:    %.1f%%\n", (100.0 * passedTests) / totalTests);
    printf("=====================================\n");

    return (failedTests == 0) ? 0 : 1;
}