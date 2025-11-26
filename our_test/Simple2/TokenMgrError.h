#ifndef TOKEN_MGR_ERROR_H
#define TOKEN_MGR_ERROR_H

/* Token Manager Error definitions */
typedef struct TokenMgrError
{
    char message[256];
    int errorCode;
} TokenMgrError;

/* Error handling function */
void TokenMgrError_ThrowError(const char *message);

#endif /* TOKEN_MGR_ERROR_H */