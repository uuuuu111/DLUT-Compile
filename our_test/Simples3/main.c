#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 基础结构体 */
#include "Token.h"
#include "CharStream.h"

/* Constants 和 TokenManager */
#include "Simple3Constants.h"
#include "Simple3TokenManager.h"

/* 解析器 */
#include "Simple3.h"

/* ==================== CharStream 实现 ==================== */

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

/* ==================== Token 操作函数 ==================== */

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

/* ==================== Parser 定义 ==================== */

typedef struct
{
    Simple3TokenManager *tokenManager;
    Token *currentToken;
    int errorCount;
    int nestingLevel;
} Parser;

Parser *Parser_Create(CharStream *charStream)
{
    Parser *parser = (Parser *)malloc(sizeof(Parser));
    if (!parser)
        return NULL;

    parser->tokenManager = Simple3TokenManager_New(charStream);
    parser->currentToken = NULL;
    parser->errorCount = 0;
    parser->nestingLevel = 0;

    return parser;
}

void Parser_Advance(Parser *parser)
{
    if (parser->currentToken)
    {
        Token_Delete(parser->currentToken);
    }
    parser->currentToken = Simple3TokenManager_GetNextToken(parser->tokenManager);
}

int Parser_ParseMatchedBraces(Parser *parser);

int Parser_ParseInput(Parser *parser)
{
    printf("    Parsing Input...\n");

    Parser_Advance(parser);

    int nestingLevel = Parser_ParseMatchedBraces(parser);

    /* ✅ 检查是否有错误 */
    if (parser->errorCount > 0)
    {
        printf("    Parse FAILED due to %d error(s)\n", parser->errorCount);
        return 0;
    }

    /* ✅ 检查是否到达 EOF */
    if (!parser->currentToken || parser->currentToken->kind == 0)
    {
        printf("    Found EOF - Parse successful!\n");
        printf("    Nesting level: %d\n", nestingLevel);
        parser->nestingLevel = nestingLevel;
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

    /* ✅ 检查当前 token 是否有效 */
    if (!parser->currentToken)
    {
        printf("      ERROR: Unexpected end of input, expected '{'\n");
        parser->errorCount++;
        return 0;
    }

    /* "{" */
    if (parser->currentToken->kind != LBRACE)
    {
        printf("      ERROR: Expected '{' but found kind=%d\n",
               parser->currentToken->kind);
        parser->errorCount++;
        return 0;
    }
    printf("        Found '{'\n");
    Parser_Advance(parser);

    int nested_count = 0;

    /* ✅ 检查是否有嵌套 */
    if (parser->currentToken && parser->currentToken->kind == LBRACE)
    {
        nested_count = Parser_ParseMatchedBraces(parser);
        /* ✅ 如果嵌套解析失败，立即返回 */
        if (parser->errorCount > 0)
        {
            return 0;
        }
    }

    /* ✅ 检查当前 token 是否有效 */
    if (!parser->currentToken)
    {
        printf("      ERROR: Unexpected end of input, expected '}'\n");
        parser->errorCount++;
        return 0;
    }

    /* "}" */
    if (parser->currentToken->kind != RBRACE)
    {
        printf("      ERROR: Expected '}' but found kind=%d\n",
               parser->currentToken->kind);
        parser->errorCount++;
        return 0;
    }
    printf("        Found '}'\n");
    Parser_Advance(parser);

    return nested_count + 1;
}

void Parser_Delete(Parser *parser)
{
    if (!parser)
        return;
    if (parser->currentToken)
        Token_Delete(parser->currentToken);
    if (parser->tokenManager)
        Simple3TokenManager_Delete(parser->tokenManager);
    free(parser);
}

/* ==================== 测试用例 ==================== */

typedef struct
{
    const char *input;
    const char *description;
    int expectedNestingLevel;
    int shouldSucceed;
} TestCase;

void PrintInput(const char *input)
{
    printf("\"");
    for (int j = 0; input[j] != '\0'; j++)
    {
        switch (input[j])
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
            printf("%c", input[j]);
        }
    }
    printf("\"");
}

int main(int argc, char *argv[])
{
    TestCase testCases[] = {
        /* 基础有效测试 */
        {"{}", "Single pair of braces", 1, 1},
        {"{{}}", "One level of nesting", 2, 1},
        {"{{{}}}", "Two levels of nesting", 3, 1},
        {"{{{{}}}}", "Three levels of nesting", 4, 1},

        /* 空格和换行符 */
        {"{ }", "Braces with spaces", 1, 1},
        {"{\t}", "Braces with tabs", 1, 1},
        {"{\n}", "Braces with newline", 1, 1},
        {"{  \t  \n  }", "Braces with mixed whitespace", 1, 1},

        /* 复杂嵌套 */
        {"{ { } }", "Nested with spaces", 2, 1},
        {"{ { { } } }", "Complex nesting with spaces", 3, 1},

        /* 错误情况 - 应该失败 */
        {"{", "Unclosed brace", 0, 0},
        {"}", "Unmatched closing brace", 0, 0},
        {"}{", "Wrong order", 0, 0},
        {"{}{}", "Multiple sequential pairs (invalid)", 0, 0},
        {"{ {", "Unclosed nested brace", 0, 0},
        {"} }", "Extra closing braces", 0, 0},
        {"{ } {", "Missing closing brace", 0, 0},
        {"{}}}", "Unbalanced braces - extra close", 0, 0},
        {"{{}{}}", "Multiple groups (invalid syntax)", 0, 0},

        {NULL, NULL, 0, 0}};

    printf("=====================================================\n");
    printf("Simple3 Parser Test Suite\n");
    printf("=====================================================\n\n");

    int totalTests = 0;
    int passedTests = 0;
    int failedTests = 0;

    for (int i = 0; testCases[i].input != NULL; i++)
    {
        totalTests++;

        printf("Test %d: %s\n", i + 1, testCases[i].description);
        printf("  Input: ");
        PrintInput(testCases[i].input);
        printf("\n");
        printf("  Expected: %s (level %d)\n",
               testCases[i].shouldSucceed ? "SUCCESS" : "FAILURE",
               testCases[i].expectedNestingLevel);

        CharStream *charStream = CharStream_Create(testCases[i].input);
        if (!charStream)
        {
            printf("  ERROR: Failed to create CharStream\n");
            failedTests++;
            continue;
        }

        Parser *parser = Parser_Create(charStream);
        if (!parser)
        {
            printf("  ERROR: Failed to create Parser\n");
            CharStream_Delete(charStream);
            failedTests++;
            continue;
        }

        int parseResult = Parser_ParseInput(parser);

        int testPassed = 1;

        /* ✅ 验证解析结果 */
        if (parseResult != testCases[i].shouldSucceed)
        {
            testPassed = 0;
        }
        else if (testCases[i].shouldSucceed &&
                 parser->nestingLevel != testCases[i].expectedNestingLevel)
        {
            testPassed = 0;
        }

        if (testPassed)
        {
            printf("  Result: %s ✓ PASS\n",
                   parseResult ? "SUCCESS" : "FAILED (as expected)");
            if (parseResult)
            {
                printf("  Nesting Level: %d (expected %d) ✓\n",
                       parser->nestingLevel,
                       testCases[i].expectedNestingLevel);
            }
            passedTests++;
        }
        else
        {
            printf("  Result: %s ✗ FAIL\n",
                   parseResult ? "SUCCESS" : "FAILED");
            printf("  Expected: %s, Got: %s\n",
                   testCases[i].shouldSucceed ? "SUCCESS" : "FAILURE",
                   parseResult ? "SUCCESS" : "FAILURE");
            if (testCases[i].shouldSucceed)
            {
                printf("  Nesting Level: %d (expected %d) ✗\n",
                       parser->nestingLevel,
                       testCases[i].expectedNestingLevel);
            }
            failedTests++;
        }

        Parser_Delete(parser);
        CharStream_Delete(charStream);
        printf("\n");
    }

    printf("=====================================================\n");
    printf("Test Summary\n");
    printf("=====================================================\n");
    printf("Total Tests:  %d\n", totalTests);
    printf("Passed Tests: %d\n", passedTests);
    printf("Failed Tests: %d\n", failedTests);
    printf("Pass Rate:    %.1f%%\n", (100.0 * passedTests) / totalTests);
    printf("=====================================================\n");

    return (failedTests == 0) ? 0 : 1;
}