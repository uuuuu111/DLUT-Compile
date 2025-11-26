#ifndef SIMPLE2_CONSTANTS_H
#define SIMPLE2_CONSTANTS_H

/* Simple2 Token Constants */
/* 基于 Simple2.jj 中的 SKIP 和 TOKEN 规则 */

/* Token types */
#define EOF_TOKEN 0

/* SKIP tokens (词法分析器识别但不返回给解析器) */
#define SKIP_SPACE 1
#define SKIP_TAB 2
#define SKIP_NEWLINE 3
#define SKIP_CR 4

/* Regular tokens (返回给解析器的 token) */
#define LBRACE 5 /* { */
#define RBRACE 6 /* } */

/* Total token count */
#define SIMPLE2_TOKEN_COUNT 7

/* Token image strings for debugging */
static const char *Simple2_tokenImage[] = {
    "<EOF>",
    "<SPACE>",
    "<TAB>",
    "<NEWLINE>",
    "<CR>",
    "{",
    "}",
};

#endif /* SIMPLE2_CONSTANTS_H */