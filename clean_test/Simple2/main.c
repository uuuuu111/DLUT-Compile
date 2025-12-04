#include "Simple2Parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 测试用例结构体 */
typedef struct
{
    const char *input;
    const char *description;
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
int RunTestCase(const TestCase *test, int testId)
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

    Simple2Parser *parser = Simple2Parser_New(cs);
    if (!parser)
    {
        fprintf(stderr, " FAIL (无法创建解析器)\n");
        CharStream_Delete(cs);
        fclose(testFile);
        return 0;
    }

    Simple2Parser_Start(parser);
    ParseTreeNode *result = Simple2_Input(parser);

    /* 判断解析是否成功：没有错误且成功构建语法树 */
    int parseSucceeded = (parser->errorCount == 0) && (result != NULL);

    /* 与期望结果比较 */
    int passed = (parseSucceeded == test->shouldSucceed);

    printf("  Test %d: %s\n", testId, test->description);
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

    Simple2Parser_Delete(parser);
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
        /* 有效的输入 */
        {"{}", "Simple braces", 1},
        {"{{}}", "Nested braces", 1},
        {"{{{}}}", "Deeply nested braces", 1},
        {"{ }", "Braces with spaces", 1},
        {"{\t}", "Braces with tabs", 1},
        {"{  \t  }", "Braces with mixed whitespace", 1},
        {"{{{{{}}}}}", "Very deeply nested", 1},
        {"{ { } }", "Spaced nested", 1},
        {"{}{}", "Multiple groups without nesting", 1},

        /* 无效的输入 */
        {"{", "Unclosed brace", 0},
        {"}", "Unmatched closing brace", 0},
        {"}{", "Wrong order", 0},
        {"{ {", "Unclosed nested brace", 0},
        {"} }", "Extra closing braces", 0},
        {"{ } {", "Missing closing brace", 0},
    };

    int numTests = sizeof(tests) / sizeof(tests[0]);

    printf("=====================================\n");
    printf("Simple2 Parser Test Suite\n");
    printf("=====================================\n\n");

    /* 验证测试用例的期望值是否正确 */
    int validationErrors = 0;
    for (int i = 0; i < numTests; i++)
    {
        int shouldSucceed = CheckParenthesesMatch(tests[i].input);
        if (shouldSucceed != tests[i].shouldSucceed)
        {
            validationErrors++;
            printf("Warning: Test case %d validation mismatch\n", i + 1);
            printf("  Input: '%s'\n", tests[i].input);
            printf("  CheckParenthesesMatch returns: %d\n", shouldSucceed);
            printf("  Test expects: %d\n\n", tests[i].shouldSucceed);
        }
    }

    if (validationErrors > 0)
    {
        printf("Validation warnings: %d\n\n", validationErrors);
    }

    /* 运行所有测试用例 */
    for (int i = 0; i < numTests; i++)
    {
        if (RunTestCase(&tests[i], i + 1))
        {
            passedTests++;
        }
        totalTests++;
    }

    /* 打印总结 */
    printf("=====================================\n");
    printf("Test Summary\n");
    printf("=====================================\n");
    printf("Total tests:   %d\n", totalTests);
    printf("Passed:        %d\n", passedTests);
    printf("Failed:        %d\n", totalTests - passedTests);
    printf("Pass rate:     %.1f%%\n", (100.0 * passedTests) / totalTests);

    if (validationErrors > 0)
    {
        printf("Validation warnings: %d\n", validationErrors);
    }

    printf("=====================================\n");

    /* 清理临时文件 */
    remove("test_input.txt");

    return (passedTests == totalTests) ? 0 : 1;
}