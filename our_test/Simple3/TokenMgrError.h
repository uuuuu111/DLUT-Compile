#ifndef TOKENMGRERROR_H
#define TOKENMGRERROR_H

#include <stdlib.h>

typedef struct {
  char *message;
  int errorCode;
} TokenMgrError;

TokenMgrError* TokenMgrError_New(const char *message);
void TokenMgrError_Delete(TokenMgrError *e);

#endif
