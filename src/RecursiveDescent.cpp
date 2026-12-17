#include "../include/tree.h"
#include "../include/language.h"
#include <ctype.h>

static treeNode_t *getG(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getN(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getE(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getT(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getP(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getF(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getV(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getOperator(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getAssignment(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getIf(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getOperators(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getFunction(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getFunctions(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getFunctionParameters(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getCall(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getReturn(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getCallParameters(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getIn(treeNode_t **nodesArray, size_t *token);
static treeNode_t *getOut(treeNode_t **nodesArray, size_t *token);

struct keywords_t
{
    const char *string;
    nodeData_t operatorNumber;

};

const keywords_t keywords[] = {
                               {"sin", {.op = SIN}}, {"cos", {.op = COS}}, {"tan", {.op = TAN}}, {"cot", {.op = COT}}, {"arcsin", {.op = ARCSIN}},
                               {"arccos", {.op = ARCCOS}}, {"arctan", {.op = ARCTAN}}, {"arccot", {.op = ARCCOT}}, {"sinh", {.op = SINH}},
                               {"cosh", {.op = COSH}}, {"tanh", {.op = TANH}}, {"coth", {.op = COTH}}, {"ln", {.op = LN}},
                               {"sqrt", {.op = SQRT}}, {"if", {.op = IF}}, {"call", {.op = CALL}}, {"return", {.op = RETURN}}, {"out", {.op = OUT}},
                               {"in", {.op = IN}}, {"while", {.op = WHILE}}
                              };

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
#define _CALL              createNode(OP, {.op = CALL}, NULL, NULL)
#define _CALL_PARAM        createNode(OP, {.op = CALL_PARAM}, NULL, NULL)
#define _OUT               createNode(OP, {.op = OUT}, NULL, NULL)
#define _IN                createNode(OP, {.op = IN}, NULL, NULL)
#define _WHILE             createNode(OP, {.op = WHILE}, NULL, NULL)

#define _CL(X)          copyTree(X->left)
#define _CR(X)          copyTree(X->right)

treeNode_t *lexicalAnalysis(const char *fileName)
{
    FILE *filePointer = NULL;

    if (fileOpening(&filePointer, fileName, "r") == 1)
    {
        return NULL;
    }

    struct stat fileInfo;
    if (stat(fileName, &fileInfo) == -1)
        return NULL;

    char *treeBuffer = NULL;
    if ((treeBuffer = (char*)(calloc((size_t)fileInfo.st_size + 1, sizeof(char)))) == NULL)
    {
        fprintf(stderr, "ERROR: allocation error\n");

        return NULL;
    }

    if (fread(treeBuffer, sizeof(char), (size_t)fileInfo.st_size, filePointer) < (size_t)fileInfo.st_size)
    {
        fprintf(stderr, "ERROR: incorrect reading from file\n");

        return NULL;
    }

    closeFile(&filePointer);

    size_t token = 0;//TODO naming

    treeNode_t **nodesArray = NULL;
    if ((nodesArray = (treeNode_t**)(calloc((size_t)fileInfo.st_size + 1, sizeof(treeNode_t*)))) == NULL)
    {
        fprintf(stderr, "ERROR: allocation error\n");

        return NULL;
    }

    size_t elemCounter = 0;

    while (token < (size_t)fileInfo.st_size)
    {
        if (isspace(treeBuffer[token]))
        {
            token++;
            continue;
        }
        else if (isdigit(treeBuffer[token]))
        {
            size_t start = token;
            while (isdigit(treeBuffer[token])) token++;

            long number = strtol(&treeBuffer[start], NULL, 10);
            nodesArray[elemCounter] = _NUM(number);
        }
        else if (isalpha(treeBuffer[token]) || (treeBuffer[token] == '_'))
        {
            size_t start = token;
            token++;

            while (isalpha(treeBuffer[token]) || isdigit(treeBuffer[token]) || (treeBuffer[token] == '_')) token++;

            char *string = strndup(&treeBuffer[start], token - start);

            bool isKeyword = false;
            size_t keywordsCount = sizeof(keywords) / sizeof(keywords[0]);
            for (size_t i = 0; i < keywordsCount; i++)
            {
                if (strcmp(keywords[i].string, string) == 0)
                {
                    nodesArray[elemCounter] = createNode(OP, keywords[i].operatorNumber, NULL, NULL);
                    free(string);
                    isKeyword = true;
                    break;
                }
            }

            if (!isKeyword)
            {
                int index = tableNamesAdd(&variableTable, string);
                nodesArray[elemCounter] = _VAR((size_t)index);
            }
        }
        else
        {
            if      (treeBuffer[token] == '+') nodesArray[elemCounter] = _ADD(NULL, NULL);
            else if (treeBuffer[token] == '-') nodesArray[elemCounter] = _SUB(NULL, NULL);//TODO - add unary minus
            else if (treeBuffer[token] == '*') nodesArray[elemCounter] = _MUL(NULL, NULL);
            else if (treeBuffer[token] == '/') nodesArray[elemCounter] = _DIV(NULL, NULL);
            else if (treeBuffer[token] == '^') nodesArray[elemCounter] = _EXP(NULL, NULL);
            else if (treeBuffer[token] == '$') nodesArray[elemCounter] = _END_OF_PROGRAM;
            else if (treeBuffer[token] == '(') nodesArray[elemCounter] = _OPEN_PARENTHESIS;
            else if (treeBuffer[token] == ')') nodesArray[elemCounter] = _CLOSE_PARENTHESIS;
            else if (treeBuffer[token] == '=') nodesArray[elemCounter] = _ASSIGNMENT;
            else if (treeBuffer[token] == ';') nodesArray[elemCounter] = _SEMICOLON;
            else if (treeBuffer[token] == '{') nodesArray[elemCounter] = _OPEN_BRACE;
            else if (treeBuffer[token] == '}') nodesArray[elemCounter] = _CLOSE_BRACE;
            else
            {
                lexicalError(treeBuffer, (int)token, "$");
            }

            token++;
        }

        elemCounter++;
    }

    free(treeBuffer);

    // for (size_t i = 0; i < elemCounter; i++)
    // {
    //     treeDump(nodesArray[i]);
    // }

    token = 0;

    treeNode_t *root = NULL;
    if ((root = getG(nodesArray, &token)) == NULL)
    {
        return NULL;
    }

    treeDump(root);

    free(nodesArray);
    token++;

    return root;
}

__attribute__((noreturn)) void lexicalError(const char *buffer, int token, const char *expected)
{
    fprintf(stderr, "Lexical error: expected <<%s>>, got <<%c>>\n", expected, buffer[token]);

    size_t start = (size_t)token;
    while (start > 0 && buffer[start - 1] != '\n') start--;
    size_t end = (size_t)token;
    while (buffer[end] != '\0' && buffer[end] != '\n') end++;

    fprintf(stderr, "%.*s\n", (int)(end - start), buffer + start);

    for (size_t i = start; i < (size_t)token; i++) fprintf(stderr, " ");
    fprintf(stderr, "^\n");

    for (size_t i = start; i < (size_t)token; i++) fprintf(stderr, " ");
    fprintf(stderr, "\033[032m%s\n\033[0m", expected);

    for (size_t i = 0; i < (size_t)token; i++) fprintf(stderr, " ");
    fprintf(stderr, "^\n");

    for (size_t i = 0; i < (size_t)token; i++) fprintf(stderr, " ");
    fprintf(stderr, "\033[032m%s\n\033[0m", expected);

    exit(EXIT_FAILURE);
}

treeNode_t *getG(treeNode_t **nodesArray, size_t *token)
{
    if (*nodesArray == NULL)
    {
        return NULL;
    }

    treeNode_t *node = getFunctions(nodesArray, token);

    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == END_OF_PROGRAM)
    {
        (*token)++;
    }
    else
    {
        syntaxError(nodesArray, token, '$');
        return NULL;
    }

    return node;
}

treeNode_t *getFunctions(treeNode_t **nodesArray, size_t *token)
{
    assert(nodesArray);
    assert(*nodesArray);
    assert(token);

    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CLOSE_BRACE)
    {
        return NULL;
    }
    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == END_OF_PROGRAM)
    {
        return nodesArray[*token];
    }

    treeNode_t *node = getFunction(nodesArray, token);

    treeNode_t *op = _FUNC;
    op->left = node;
    op->right = getFunctions(nodesArray, token);

    return op;
}

treeNode_t *getFunction(treeNode_t **nodesArray, size_t *token)
{
    if (nodesArray[*token]->type != VAR)
    {
        syntaxError(nodesArray, token, 'f');
    }

    treeNode_t *node = nodesArray[*token];
    (*token)++;

    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == OPEN_PARENTHESIS)
    {
        free(nodesArray[*token]);
        (*token)++;

        node->left = getFunctionParameters(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CLOSE_PARENTHESIS)
        {
            free(nodesArray[*token]);
            (*token)++;
        }
        else
        {
            syntaxError(nodesArray, token, ')');
        }
    }
    else
    {
        syntaxError(nodesArray, token, '(');
    }

    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == OPEN_BRACE)
    {
        free(nodesArray[*token]);
        (*token)++;

        node->right = getOperators(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CLOSE_BRACE)
        {
            free(nodesArray[*token]);
            (*token)++;

            return node;
        }
        else
        {
            syntaxError(nodesArray, token, '}');
        }
    }
    else
    {
        syntaxError(nodesArray, token, '{');
    }

    return node;
}

treeNode_t *getFunctionParameters(treeNode_t **nodesArray, size_t *token)
{
    if (nodesArray[*token]->type == VAR)
    {
        treeNode_t *node = _PARAM;
        node->left = nodesArray[*token];
        (*token)++;

        node->right = getFunctionParameters(nodesArray, token);

        return node;
    }

    return NULL;
}

treeNode_t *getCallParameters(treeNode_t **nodesArray, size_t *token)
{
    if (nodesArray[*token]->type == VAR)
    {
        treeNode_t *node = _CALL_PARAM;
        node->left = nodesArray[*token];
        (*token)++;

        node->right = getCallParameters(nodesArray, token);

        return node;
    }

    return NULL;
}

treeNode_t *getReturn(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = nodesArray[*token];
    (*token)++;


    if (!(nodesArray[*token]->type == OP && nodesArray[*token]->data.op == SEMICOLON))
    {
        node->left = getE(nodesArray, token);
    }

    return node;
}

treeNode_t *getOperators(treeNode_t **nodesArray, size_t *token)
{
    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CLOSE_BRACE)
    {
        return NULL;
    }
    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == END_OF_PROGRAM)
    {
        return nodesArray[*token];
    }

    treeNode_t *node = getOperator(nodesArray, token);

    treeNode_t *op = _SEMICOLON;
    op->left = node;
    op->right = getOperators(nodesArray, token);

    return op;
}

treeNode_t *getOperator(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = NULL;

    if (nodesArray[*token]->type == VAR)
    {
        node = getAssignment(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == SEMICOLON)
        {
            free(nodesArray[*token]);
            (*token)++;

            return node;
        }
        else
        {
            syntaxError(nodesArray, token, ';');
        }
    }
    else if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == IF)
    {
        return getIf(nodesArray, token);
    }
    else if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CALL)
    {
        node = getCall(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == SEMICOLON)
        {
            free(nodesArray[*token]);
            (*token)++;

            return node;
        }
        else
        {
            syntaxError(nodesArray, token, ';');
        }
    }
    else if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == IN)//TODO - сделать макрос
    {
        node = getIn(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == SEMICOLON)
        {
            free(nodesArray[*token]);
            (*token)++;

            return node;
        }
        else
        {
            syntaxError(nodesArray, token, ';');
        }
    }
    else if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == OUT)
    {
        node = getOut(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == SEMICOLON)
        {
            free(nodesArray[*token]);
            (*token)++;

            return node;
        }
        else
        {
            syntaxError(nodesArray, token, ';');
        }
    }
    else if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == RETURN)
    {
        node = getReturn(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == SEMICOLON)
        {
            free(nodesArray[*token]);
            (*token)++;

            return node;
        }
        else
        {
            syntaxError(nodesArray, token, ';');
        }
    }
    else if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == OPEN_BRACE)
    {
        free(nodesArray[*token]);
        (*token)++;

        node = getOperators(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CLOSE_BRACE)
        {
            free(nodesArray[*token]);
            (*token)++;

            return node;
        }
        else
        {
            syntaxError(nodesArray, token, '}');
        }
    }
    else
    {
        syntaxError(nodesArray, token, '$');
    }
}

treeNode_t *getIn(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = nodesArray[*token];
    (*token)++;

    node->left = getE(nodesArray, token);

    return node;
}

treeNode_t *getOut(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = nodesArray[*token];
    (*token)++;

    node->left = getE(nodesArray, token);

    return node;
}

treeNode_t *getAssignment(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *lValue = getV(nodesArray, token);

    treeNode_t *node = NULL;

    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == ASSIGNMENT)
    {
        node = nodesArray[*token];
        (*token)++;
        treeNode_t *rValue = getE(nodesArray, token);

        node->left  = lValue;
        node->right = rValue;
    }
    else
    {
        syntaxError(nodesArray, token, '=');
    }

    return node;
}

treeNode_t *getCall(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *callNode = nodesArray[*token];
    (*token)++;

    if (tableNamesGet(&variableTable, nodesArray[*token]->data.varIndex) != NULL)
    {
        callNode->left = nodesArray[*token];
        (*token)++;

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == OPEN_PARENTHESIS)
        {
            free(nodesArray[*token]);
            (*token)++;
            treeNode_t *node = getCallParameters(nodesArray, token);

            if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CLOSE_PARENTHESIS)
            {
                free(nodesArray[*token]);
                callNode->left->left = node;
                (*token)++;
            }
            else
            {
                syntaxError(nodesArray, token, ')');
            }
        }
        else
        {
            syntaxError(nodesArray, token, '(');
        }
    }
    else
    {
        syntaxError(nodesArray, token, '$');
    }


    return callNode;
}

treeNode_t *getIf(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *ifNode = nodesArray[*token];
    treeNode_t *opNode = NULL;
    (*token)++;

    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == OPEN_PARENTHESIS)
    {
        free(nodesArray[*token]);
        (*token)++;

        treeNode_t *node = getE(nodesArray, token);

        if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CLOSE_PARENTHESIS)
        {
            free(nodesArray[*token]);
            (*token)++;

            opNode = getOperator(nodesArray, token);

            ifNode->left  = node;
            ifNode->right = opNode;
        }
        else
        {
            syntaxError(nodesArray, token, ')');
        }
    }
    else
    {
        syntaxError(nodesArray, token, '(');
    }

    return ifNode;
}

treeNode_t *getE(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = getT(nodesArray, token);

    while ((nodesArray[*token]->type == OP && nodesArray[*token]->data.op == ADD) || (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == SUB))
    {
        treeNode_t *operation = nodesArray[*token];
        (*token)++;

        treeNode_t *secondNode = getT(nodesArray, token);

        operation->left  = node;
        operation->right = secondNode;

        node = operation;
    }

    return node;
}

treeNode_t *getT(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = getF(nodesArray, token);

    while ((nodesArray[*token]->type == OP && nodesArray[*token]->data.op == MUL) || (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == DIV))
    {
        treeNode_t *operation = nodesArray[*token];
        (*token)++;

        treeNode_t *secondNode = getF(nodesArray, token);

        operation->left  = node;
        operation->right = secondNode;

        node = operation;
    }

    return node;
}

treeNode_t *getF(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = getP(nodesArray, token);

    while (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == EXP)
    {
        treeNode_t *operation = nodesArray[*token];
        (*token)++;

        treeNode_t *secondNode = getP(nodesArray, token);

        operation->left  = node;
        operation->right = secondNode;

        node = operation;
    }

    return node;
}

treeNode_t *getP(treeNode_t **nodesArray, size_t *token)
{
    if (nodesArray[*token]->type == OP && nodesArray[*token]->data.op == OPEN_PARENTHESIS)
    {
        (*token)++;
        treeNode_t *node = getE(nodesArray, token);
        if (!(nodesArray[*token]->type == OP && nodesArray[*token]->data.op == CLOSE_PARENTHESIS)) syntaxError(nodesArray, token, ')');
        (*token)++;

        return node;
    }
    else if (nodesArray[*token]->type == NUM) return getN(nodesArray, token);
    else if (nodesArray[*token]->type == VAR) return getV(nodesArray, token);
    else if (nodesArray[*token]->data.op == CALL) return getCall(nodesArray, token);
    else syntaxError(nodesArray, token, '0');

    return NULL;
}

treeNode_t *getN(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = nodesArray[*token];
    (*token)++;

    return node;
}

treeNode_t *getV(treeNode_t **nodesArray, size_t *token)
{
    treeNode_t *node = nodesArray[*token];
    (*token)++;

    return node;
}

__attribute__((noreturn)) void syntaxError(treeNode_t **nodesArray, size_t *token, char expected)
{
    fprintf(stderr, "Syntax error: expected <<%c>> at token %zu\n", expected, *token);

    for (size_t i = *token; nodesArray[i] != NULL; i++)
    {
        if (nodesArray[i]->type == NUM)      fprintf(stderr, "%ld ", (long)nodesArray[i]->data.val);
        else if (nodesArray[i]->type == VAR) fprintf(stderr, "%s ", tableNamesGet(&variableTable, nodesArray[i]->data.varIndex));
        else                                 fprintf(stderr, "[op:%d] ", nodesArray[i]->data.op);
    }

    treeDump(nodesArray[*token]);

    fprintf(stderr, "\n^\n\033[032m%c\n\033[0m", expected);

    exit(EXIT_FAILURE);
}

#undef _NUM
#undef _VAR

#undef _ADD
#undef _SUB
#undef _MUL
#undef _DIV
#undef _EXP
#undef _SIN
#undef _COS
#undef _TAN
#undef _COT
#undef _ARCSIN
#undef _ARCCOS
#undef _ARCTAN
#undef _ARCCOT
#undef _SINH
#undef _COSH
#undef _TANH
#undef _COTH
#undef _LN
#undef _SQRT
#undef _UNARY_MINUS

#undef _END_OF_PROGRAM
#undef _OPEN_PARENTHESIS
#undef _CLOSE_PARENTHESIS
#undef _IF
#undef _ASSIGNMENT
#undef _SEMICOLON
#undef _OPEN_BRACE
#undef _CLOSE_BRACE
#undef _FUNC
#undef _PARAM
#undef _CALL
#undef _CALL_PARAM
#undef _RETURN
#undef _OUT
#undef _IN
#undef _WHILE

#undef _CL
#undef _CR
