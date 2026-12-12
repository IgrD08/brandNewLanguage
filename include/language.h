#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <math.h>
#include "tree.h"

treeNode_t *lexicalAnalysis(const char *fileName);

__attribute__((noreturn)) void lexicalError(const char *buffer, int token, const char *expected);
__attribute__((noreturn)) void syntaxError(treeNode_t **nodesArray, size_t *token, char expected);

#endif // LANGUAGE_H
