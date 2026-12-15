#ifndef DSL_H
#define DSL_H

#include "tree.h"

#define _NUM(X) createNode(NUM, {.val = X}, NULL, NULL)
#define _VAR(X) createNode(VAR, {.varIndex = X}, NULL, NULL)

#define _ADD(X, Y)      createNode(OP, {.op = ADD}, X, Y)
#define _SUB(X, Y)      createNode(OP, {.op = SUB}, X, Y)
#define _MUL(X, Y)      createNode(OP, {.op = MUL}, X, Y)
#define _DIV(X, Y)      createNode(OP, {.op = DIV}, X, Y)
#define _EXP(X, Y)      createNode(OP, {.op = EXP}, X, Y)
#define _SIN(X)         createNode(OP, {.op = SIN}, NULL, X)
#define _COS(X)         createNode(OP, {.op = COS}, NULL, X)
#define _TAN(X)         createNode(OP, {.op = TAN}, NULL, X)
#define _COT(X)         createNode(OP, {.op = COT}, NULL, X)
#define _ARCSIN(X)      createNode(OP, {.op = ARCSIN}, NULL, X)
#define _ARCCOS(X)      createNode(OP, {.op = ARCCOS}, NULL, X)
#define _ARCTAN(X)      createNode(OP, {.op = ARCTAN}, NULL, X)
#define _ARCCOT(X)      createNode(OP, {.op = ARCCOT}, NULL, X)
#define _SINH(X)        createNode(OP, {.op = SINH}, NULL, X)
#define _COSH(X)        createNode(OP, {.op = COSH}, NULL, X)
#define _TANH(X)        createNode(OP, {.op = TANH}, NULL, X)
#define _COTH(X)        createNode(OP, {.op = COTH}, NULL, X)
#define _LN(X)          createNode(OP, {.op = LN}, NULL, X)
#define _SQRT(X)        createNode(OP, {.op = SQRT}, NULL, X)
#define _UNARY_MINUS(X) createNode(OP, {.op = UNARY_MINUS}, NULL, X)

#define _END_OF_PROGRAM    createNode(OP, {.op = END_OF_PROGRAM}, NULL, NULL)
#define _OPEN_PARENTHESIS  createNode(OP, {.op = OPEN_PARENTHESIS}, NULL, NULL)
#define _CLOSE_PARENTHESIS createNode(OP, {.op = CLOSE_PARENTHESIS}, NULL, NULL)
#define _IF                createNode(OP, {.op = IF}, NULL, NULL)
#define _ASSIGNMENT        createNode(OP, {.op = ASSIGNMENT}, NULL, NULL)
#define _SEMICOLON         createNode(OP, {.op = SEMICOLON}, NULL, NULL)
#define _OPEN_BRACE        createNode(OP, {.op = OPEN_BRACE}, NULL, NULL)
#define _CLOSE_BRACE       createNode(OP, {.op = CLOSE_BRACE}, NULL, NULL)
#define _FUNC              createNode(OP, {.op = FUNC}, NULL, NULL)
#define _PARAM             createNode(OP, {.op = PARAM}, NULL, NULL)

#define _CL(X)          copyTree(X->left)
#define _CR(X)          copyTree(X->right)

#endif // DSL_H
