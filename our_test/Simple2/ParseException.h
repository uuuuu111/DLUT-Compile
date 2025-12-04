#ifndef PARSEEXCEPTION_H
#define PARSEEXCEPTION_H

#include <stdlib.h>

typedef struct {
  char *message;
  int errorCode;
} ParseException;

ParseException* ParseException_New(const char *message);
void ParseException_Delete(ParseException *e);

#endif
