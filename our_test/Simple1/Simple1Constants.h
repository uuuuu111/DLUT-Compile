#ifndef SIMPLE1_CONSTANTS_H
#define SIMPLE1_CONSTANTS_H

/* Token 类型定义 */
#define NEWLINE 1
#define CARRIAGE_RETURN 2
#define LBRACE 3
#define RBRACE 4
#define EOF_TOKEN 0

/* Token 名称数组 */
static const char *tokenImage[] = {
    "<EOF>",
    "<NEWLINE>",
    "<CARRIAGE_RETURN>",
    "<LBRACE>",
    "<RBRACE>",
};

#endif /* SIMPLE1_CONSTANTS_H */