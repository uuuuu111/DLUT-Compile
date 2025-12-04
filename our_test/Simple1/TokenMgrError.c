#include "TokenMgrError.h"
#include <string.h>

TokenMgrError* TokenMgrError_New(const char *message) {
  TokenMgrError *e = (TokenMgrError*)malloc(sizeof(TokenMgrError));
  if (!e) return NULL;
  if (message) {
    e->message = (char*)malloc(strlen(message) + 1);
    if (e->message) strcpy(e->message, message);
  } else {
    e->message = NULL;
  }
  e->errorCode = 0;
  return e;
}

void TokenMgrError_Delete(TokenMgrError *e) {
  if (!e) return;
  if (e->message) free(e->message);
  free(e);
}
