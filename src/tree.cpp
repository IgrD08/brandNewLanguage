#include "../include/tree.h"

static void nodePrint      (treeNode_t *root, FILE *filePointer);
static void singleNodeDump (treeNode_t *root, int depth, FILE *filePointer);

treeNode_t *createNode(LanguageNodeTypes_t type, nodeData_t data, treeNode_t *left, treeNode_t *right)
{
    treeNode_t *newNode = (treeNode_t *)calloc(1, sizeof(treeNode_t));

    if (newNode == NULL)
    {
        return NULL;
    }

    newNode->type  = type;
    newNode->data  = data;
    newNode->left  = left;
    newNode->right = right;

    // if (newNode->type == OP)
    // {
    //     LOG("Tree after adding ");
    //     operationPrint(logFile, newNode->data.op);
    //     fprintf(logFile, " :\n");
    // }
    // else if (newNode->type == NUM) LOG("Tree after adding " TREE_SPEC ":\n", newNode->data.val);
    // else if (newNode->type == VAR) LOG("Tree after adding %s:\n", tableNamesGet(&variableTable, newNode->data.n));

    return newNode;
}

void deleteNode(treeNode_t *node)
{
    assert(node);

    if (node)
    {
        if (node->left)
        {
            deleteNode(node->left);
        }

        if (node->right)
        {
            deleteNode(node->right);
        }

        free(node);
    }

    return;
}

void destroyTree(treeNode_t *root)
{
    assert(root);

    deleteNode(root);

    return;
}

treeNode_t *treePrint(treeNode_t *root, const char *fileName)
{
    assert(root);
    assert(fileName);

    FILE *filePointerWrite = NULL;

    if (fileOpening(&filePointerWrite, fileName, "w") == 1)
    {
        return NULL;
    }

    nodePrint(root, filePointerWrite);

    fprintf(filePointerWrite, "\n");

    closeFile(&filePointerWrite);

    return root;
}

void nodePrint(treeNode_t *root, FILE *filePointer)
{
    assert(root);
    assert(filePointer);

    fprintf(filePointer, "( ");

    switch (root->type)
    {
        case NUM:

            fprintf(filePointer, TREE_SPEC, root->data.val);
            break;

        case VAR:

            fprintf(filePointer, "%s", tableNamesGet(&variableTable, root->data.varIndex));
            break;

        case OP:

            operationPrint(filePointer, root->data.op);
            fprintf(filePointer, " ");
            break;

        default:

            break;
    }

    if (root->left)
    {
        nodePrint(root->left, filePointer);
    }
    else
    {
        fprintf(filePointer, " nil");
    }

    if (root->right)
    {
        nodePrint(root->right, filePointer);
    }
    else
    {
        fprintf(filePointer, " nil ");
    }

    fprintf(filePointer, ")");

    return;
}

void treeDump(treeNode_t *node)
{
    if (node == NULL)
    {
        return;
    }

    time_t timeInSeconds = time(NULL);

    tm *parsedTime = localtime(&timeInSeconds);

    char time[32] = {};

    strftime(time, 32, "%Y%m%d%H%M%S", parsedTime);

    timespec ts = {};

    clock_gettime(CLOCK_REALTIME, &ts);

    long millis = ts.tv_nsec / 1000000;

    char fileName[256] = {};

    snprintf(fileName, sizeof(fileName), "logs/img/%s%ld.dot", time, millis);

    FILE *filePointer = fopen(fileName, "w");

    fprintf(filePointer, "digraph\n{\n"
                         "\tnode[shape = Mrecord];\n");

    singleNodeDump(node, 0, filePointer);

    fprintf(filePointer, "}\n");

    fclose(filePointer);

    char command[256] = {};

    snprintf(command, sizeof(command), "dot -Tsvg logs/img/%s%ld.dot -o logs/img/%s%ld.svg", time, millis, time, millis);

    system(command);

    fprintf(logFile, "<img src= img/%s%ld.svg style = \"zoom: 65%%;\">\n", time, millis);

    return;
}

void singleNodeDump(treeNode_t *node, int depth, FILE *filePointer)
{
    assert(filePointer);

    if (node == NULL)
    {
        fprintf(stderr, "ERROR: can't draw node\n");

        return;
    }

    switch (node->type)
    {
        case NUM:

            fprintf(filePointer, "\tnode%p[shape = box, style = filled, label = \"" TREE_SPEC "\", fillcolor = \"#95ff72\", color = \"#259200\"];\n",
                    node, node->data.val);
            break;

        case VAR:

            fprintf(filePointer, "\tnode%p[shape = triangle, style = filled, label = \"%s\", fillcolor = \"#00f2ff\", color = \"#0075a7\"];\n",
                    node, tableNamesGet(&variableTable, node->data.varIndex));
            break;

        case OP:

            fprintf(filePointer, "\tnode%p[shape = circle, style = filled, label = \"", node);
            operationPrint(filePointer, node->data.op);
            fprintf(filePointer, "\", fillcolor = \"#ff72fa\", color = \"#920092\"];\n");
            break;

        default:

            break;
    }

    fprintf(filePointer, "\t rank%d[shape = point, width = 0, style = invis];\n", depth);

    fprintf(filePointer, "\t{ rank = same; node%p; rank%d }\n", node, depth);

    if (depth > 0)
    {
        fprintf(filePointer, "\trank%d -> rank%d [shape = point, style = invis];\n", depth - 1, depth);
    }

    if (node->left)
    {
        fprintf(filePointer, "\tnode%p -> node%p [color = \"#3600fb\"];\n", node, node->left);

        singleNodeDump(node->left, depth + 1, filePointer);
    }

    if (node->right)
    {
        fprintf(filePointer, "\tnode%p -> node%p [color = \"#3600fb\"];\n", node, node->right);

        singleNodeDump(node->right, depth + 1, filePointer);
    }

    return;
}

void operationPrint(FILE *filePointer, LanguageOperations_t operation)
{
    assert(filePointer);

    switch (operation)
    {
        case ADD:

            fprintf(filePointer, "+");
            break;

        case SUB:

            fprintf(filePointer, "-");
            break;

        case MUL:

            fprintf(filePointer, "*");
            break;

        case DIV:

            fprintf(filePointer, "/");
            break;

        case EXP:

            fprintf(filePointer, "^");
            break;

        case SIN:

            fprintf(filePointer, "sin");
            break;

        case COS:

            fprintf(filePointer, "cos");
            break;

        case TAN:

            fprintf(filePointer, "tan");
            break;

        case COT:

            fprintf(filePointer, "cot");
            break;

        case ARCSIN:

            fprintf(filePointer, "arcsin");
            break;

        case ARCCOS:

            fprintf(filePointer, "arccos");
            break;

        case ARCTAN:

            fprintf(filePointer, "arctan");
            break;

        case ARCCOT:

            fprintf(filePointer, "arccot");
            break;

        case SINH:

            fprintf(filePointer, "sinh");
            break;

        case COSH:

            fprintf(filePointer, "cosh");
            break;

        case TANH:

            fprintf(filePointer, "tanh");
            break;

        case COTH:

            fprintf(filePointer, "coth");
            break;

        case LN:

            fprintf(filePointer, "ln");
            break;

        case SQRT:

            fprintf(filePointer, "sqrt");
            break;

        case UNARY_MINUS:

            fprintf(filePointer, "-");
            break;

        case END_OF_PROGRAM:

            fprintf(filePointer, "END_OF_PROGRAMM");
            break;

        case ASSIGNMENT:

            fprintf(filePointer, "=");
            break;

        case SEMICOLON:

            fprintf(filePointer, ";");
            break;

        case IF:

            fprintf(filePointer, "IF");
            break;

        case PARAM:

            fprintf(filePointer, "PARAM");
            break;

        case FUNC:

            fprintf(filePointer, "FUNC");
            break;

        case CALL:

            fprintf(filePointer, "CALL");
            break;

        case CALL_PARAM:

            fprintf(filePointer, "CALL_PARAM");
            break;

        case RETURN:

            fprintf(filePointer, "RETURN");
            break;

        case IN:

            fprintf(filePointer, "IN");
            break;

        case OUT:

            fprintf(filePointer, "OUT");
            break;

        default:

            break;
    }

    return;
}
