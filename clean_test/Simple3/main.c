#include "Simple3Parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 测试用例结构 */
typedef struct
{
    int id;
    const char *description;
    const char *input;
    int shouldSucceed;
} TestCase;

/* 创建测试文件 */
FILE *CreateTestFile(const char *content)
{
    FILE *f = fopen("test_input.txt", "w");
    if (!f)
        return NULL;

    if (content && strlen(content) > 0)
    {
        fprintf(f, "%s", content);
    }
    fclose(f);
    return fopen("test_input.txt", "r");
}

/* 运行单个测试用例 */
int RunTestCase(const TestCase *test)
{
    FILE *testFile = CreateTestFile(test->input);
    if (!testFile)
    {
        fprintf(stderr, "FAIL (无法创建测试文件)\n");
        return 0;
    }

    CharStream *cs = CharStream_New(testFile);
    if (!cs)
    {
        fprintf(stderr, "FAIL (无法创建CharStream)\n");
        fclose(testFile);
        return 0;
    }

    Simple3Parser *parser = Simple3Parser_New(cs);
    if (!parser)
    {
        fprintf(stderr, " FAIL (无法创建解析器)\n");
        CharStream_Delete(cs);
        fclose(testFile);
        return 0;
    }

    Simple3Parser_Start(parser);
    ParseTreeNode *result = Simple3_Input(parser);

    /* 判断解析是否成功：没有错误且成功构建语法树 */
    int parseSucceeded = (parser->errorCount == 0) && (result != NULL);

    /* 与期望结果比较 */
    int passed = (parseSucceeded == test->shouldSucceed);

    printf("  Test %d: %s\n", test->id, test->description);
    printf("    Input: \"%s\"\n", test->input);
    printf("    Expected: %s\n", test->shouldSucceed ? "SUCCESS" : "FAILURE");
    printf("    Result: %s (errors: %d)\n",
           parseSucceeded ? "SUCCESS" : "FAILURE",
           parser->errorCount);
    printf("    %s\n\n", passed ? "PASS" : "FAIL");

    if (result)
    {
        ParseTreeNode_Delete(result);
    }

    Simple3Parser_Delete(parser);
    CharStream_Delete(cs);
    fclose(testFile);

    return passed;
}

/* 括号匹配检查（用于验证测试用例的期望值） */
int CheckParenthesesMatch(const char *input)
{
    int balance = 0;
    for (int i = 0; input[i] != '\0'; i++)
    {
        if (input[i] == '{')
        {
            balance++;
        }
        else if (input[i] == '}')
        {
            balance--;
            if (balance < 0)
            {
                return 0;
            }
        }
    }
    return balance == 0;
}

/* 主测试套件 */
int main(int argc, char *argv[])
{
    int totalTests = 0;
    int passedTests = 0;

    /* 测试用例定义 */
    TestCase tests[] = {
        /* 基础有效测试 */
        {1, "Single pair of braces", "{}", 1},
        {2, "One level of nesting", "{{}}", 1},
        {3, "Two levels of nesting", "{{{}}}", 1},
        {4, "Three levels of nesting", "{{{{}}}}", 1},
        {5, "Braces with spaces", "{ }", 1},
        {6, "Braces with tabs", "{\t}", 1},

        /* 复杂嵌套 */
        {7, "Nested with spaces", "{ { } }", 1},
        {8, "Complex nesting with spaces", "{ { { } } }", 1},

        /* 错误情况 - 应该失败 */
        {9, "Unclosed brace", "{", 0},
        {10, "Unmatched closing brace", "}", 0},
        {11, "Wrong order", "}{", 0},
        {12, "Unclosed nested brace", "{ {", 0},
        {13, "Extra closing braces", "} }", 0},
        {14, "Missing closing brace", "{ } {", 0},
        {15, "Unbalanced braces - extra close", "{}}}", 0},

    };

    int numTests = sizeof(tests) / sizeof(tests[0]);

    printf("=====================================\n");
    printf("Simple3 Parser Test Suite\n");
    printf("Testing Brace Matching Grammar\n");
    printf("=====================================\n\n");

    /* 验证测试用例的期望值是否正确 */
    int validationErrors = 0;
    for (int i = 0; i < numTests; i++)
    {
        int shouldSucceed = CheckParenthesesMatch(tests[i].input);
        if (shouldSucceed != tests[i].shouldSucceed)
        {
            validationErrors++;
            printf("Warning: Test %d expectation may be wrong\n", tests[i].id);
        }
    }

    if (validationErrors > 0)
    {
        printf("\n%d test case(s) have potential expectation issues\n\n", validationErrors);
    }

    /* 运行所有测试用例 */
    for (int i = 0; i < numTests; i++)
    {
        if (RunTestCase(&tests[i]))
        {
            passedTests++;
        }
        totalTests++;
    }

    /* 打印总结 */
    printf("=====================================\n");
    printf("Summary\n");
    printf("=====================================\n");
    printf("Total tests:    %d\n", totalTests);
    printf("Passed:         %d\n", passedTests);
    printf("Failed:         %d\n", totalTests - passedTests);
    printf("Pass rate:      %.1f%%\n", (100.0 * passedTests) / totalTests);

    /* 详细分类 */
    int successTests = 0;
    int failureTests = 0;
    for (int i = 0; i < numTests; i++)
    {
        if (tests[i].shouldSucceed)
            successTests++;
        else
            failureTests++;
    }

    /* 清理临时文件 */
    remove("test_input.txt");

    return (passedTests == totalTests) ? 0 : 1;
}