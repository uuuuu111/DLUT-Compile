#include "Simple1Parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Test case structure */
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

    Simple1Parser *parser = Simple1Parser_New(cs);
    if (!parser)
    {
        fprintf(stderr, " FAIL (无法创建解析器)\n");
        CharStream_Delete(cs);
        fclose(testFile);
        return 0;
    }

    Simple1Parser_Start(parser);
    ParseTreeNode *result = Simple1_Input(parser);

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

    Simple1Parser_Delete(parser);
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
        {1, "empty input", "", 1},
        {2, "single brace", "{}", 1},
        {3, "single brace with whitespace", "{{}}", 1},
        {4, "multiple braces    ", "{}{}", 1},
        {5, "deep nesting", "{{{{}}}}", 1},
        {6, "unmatched braces", "{}{{}{", 0},
        {7, "deep nesting with whitespace", "{{{{{{}}}}}}", 1},
        {8, "missing closing brace", "{", 0},
        {9, "missing opening brace", "}", 0},
        {10, "extra closing brace", "{}}", 0},
        {11, "extra opening brace", "{}{", 0},
        {12, "wrong brace order", "}{", 0},
        {13, "multiple errors", "{{{", 0},
    };

    int numTests = sizeof(tests) / sizeof(tests[0]);

    printf("=====================================\n");
    printf("Simple1\n");
    printf("=====================================\n\n");

    /* 验证测试用例的期望值是否正确 */
    int validationErrors = 0;
    for (int i = 0; i < numTests; i++)
    {
        int shouldSucceed = CheckParenthesesMatch(tests[i].input);
        if (shouldSucceed != tests[i].shouldSucceed)
        {
            validationErrors++;
        }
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
    printf("summary\n");
    printf("=====================================\n");
    printf("test count:   %d\n", totalTests);
    printf("pass:   %d\n", passedTests);
    printf("failed:   %d\n", totalTests - passedTests);
    printf("pass rate:     %.1f%%\n", (100.0 * passedTests) / totalTests);
    printf("=====================================\n");

    /* 清理临时文件 */
    remove("test_input.txt");

    return (passedTests == totalTests) ? 0 : 1;
}