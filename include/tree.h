#ifndef TREE_H
#define TREE_H

typedef long int treeElem_t;
#define TREE_SPEC "%ld"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <cstdint>
#include <assert.h>
#include <time.h>
#include "logger.h"
#include "fileUtility.h"

enum LanguageNodeTypes_t
{
    NUM = 0,
    VAR = 1,
    OP  = 2
};

enum LanguageOperations_t
{
    ADD         = 0,
    SUB         = 1,
    MUL         = 2,
    DIV         = 3,
    EXP         = 4,
    SIN         = 5,
    COS         = 6,
    TAN         = 7,
    COT         = 8,
    ARCSIN      = 9,
    ARCCOS      = 10,
    ARCTAN      = 11,
    ARCCOT      = 12,
    SINH        = 13,
    COSH        = 14,
    TANH        = 15,
    COTH        = 16,
    LN          = 17,
    SQRT        = 18,
    UNARY_MINUS = 19,
    END_OF_PROGRAM    = 20,
    OPEN_PARENTHESIS  = 21,
    CLOSE_PARENTHESIS = 22,
    IF                = 23,
    ASSIGNMENT        = 24,
    SEMICOLON         = 25,
    OPEN_BRACE        = 26,
    CLOSE_BRACE       = 27,
    FUNC              = 28,
    PARAM             = 29,
    CALL              = 30,
    CALL_PARAM        = 31,
    RETURN            = 32,
    OUT               = 33,
    IN                = 34,
    WHILE             = 35

};

struct tableNames
{
    char **names;
    size_t size;
    size_t capacity;
};

union nodeData_t
{
    treeElem_t val;
    size_t varIndex;
    LanguageOperations_t op;
};

struct treeNode_t
{
    LanguageNodeTypes_t       type;
    nodeData_t                data;
    treeNode_t                *left;
    treeNode_t                *right;
};

extern tableNames variableTable;

treeNode_t *createNode  (LanguageNodeTypes_t type, nodeData_t data, treeNode_t *left, treeNode_t *right);

void deleteNode         (treeNode_t *node);
void destroyTree        (treeNode_t *root);

treeNode_t *treePrint   (treeNode_t *root, const char *fileName);
void operationPrint     (FILE *filePointer, LanguageOperations_t operation);

void treeDump           (treeNode_t *node);

void tableNamesInit      (tableNames *table);
char **tableNamesRealloc (tableNames *table);
int tableNamesAdd        (tableNames *table, char *string);
const char *tableNamesGet(tableNames *table, size_t index);
void tableNamesDestroy   (tableNames *table);

void compileToAsm(const char *treeFile, treeNode_t *root, const char *asmFile);

#endif // TREE_H
