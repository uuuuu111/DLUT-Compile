#include "ParseException.h"
#include <string.h>

ParseException* ParseException_New(const char *message) {
  ParseException *e = (ParseException*)malloc(sizeof(ParseException));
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

void ParseException_Delete(ParseException *e) {
  if (!e) return;
  if (e->message) free(e->message);
  free(e);
}
