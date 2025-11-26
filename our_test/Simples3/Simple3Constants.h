#ifndef SIMPLE3_CONSTANTS_H
#define SIMPLE3_CONSTANTS_H

/* Simple3 Token Constants */
/* 基于 Simple3.jj 中的定义 */

/* Token types */
#define EOF_TOKEN 0

/* SKIP tokens */
#define SKIP_SPACE 1
#define SKIP_TAB 2
#define SKIP_NEWLINE 3
#define SKIP_CR 4

/* TOKEN tokens */
#define LBRACE 5 /* { */
#define RBRACE 6 /* } */

/* Total token count */
#define SIMPLE3_TOKEN_COUNT 7

/* Token image strings for debugging */
static const char *Simple3_tokenImage[] = {
    "<EOF>",
    "<SPACE>",
    "<TAB>",
    "<NEWLINE>",
    "<CR>",
    "{",
    "}",
};

#endif /* SIMPLE3_CONSTANTS_H */