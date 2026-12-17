#include "../include/tree.h"

static void compileNode(const char *treeBufferPointer, treeNode_t *root, FILE *asmFilePointer);

int labelNumber = 1;

void compileToAsm(const char *treeFile, treeNode_t *root, const char *asmFile)
{
    FILE *treeFilePointer = NULL;
    FILE *asmFilePointer = NULL;

    if ((fileOpening(&treeFilePointer, treeFile, "r") == 1) || (fileOpening(&asmFilePointer, asmFile, "w") == 1))
    {
        return;
    }

    struct stat fileInfo;
    if (stat(treeFile, &fileInfo) == -1)
        return;

    char *treeBuffer = NULL;
    if ((treeBuffer = (char*)(calloc((size_t)fileInfo.st_size + 1, sizeof(char)))) == NULL)
    {
        fprintf(stderr, "ERROR: allocation error\n");

        return;
    }

    if (fread(treeBuffer, sizeof(char), (size_t)fileInfo.st_size, treeFilePointer) < (size_t)fileInfo.st_size)
    {
        fprintf(stderr, "ERROR: incorrect reading from file\n");

        return;
    }

    closeFile(&treeFilePointer);

    fprintf(asmFilePointer, "CALL :main\n");
    fprintf(asmFilePointer, "HLT\n\n");
    compileNode(treeBuffer, root, asmFilePointer);

    free(treeBuffer);

    closeFile(&asmFilePointer);

    return;
}

void compileNode(const char *treeBufferPointer, treeNode_t *root, FILE *asmFilePointer)
{
    if (root == NULL)
    {
        return;
    }

    switch (root->type)
    {
        case NUM:

            fprintf(asmFilePointer, "PUSH " TREE_SPEC "\n", root->data.val);
            break;

        case VAR:

            fprintf(asmFilePointer, "PUSH [BX + %zu]\n", root->data.varIndex);
            break;

        case OP:

            switch (root->data.op)
            {
                case ADD:

                    compileNode(treeBufferPointer, root->left, asmFilePointer);
                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    fprintf(asmFilePointer, "ADD\n");
                    break;

                case SUB:

                    compileNode(treeBufferPointer, root->left, asmFilePointer);
                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    fprintf(asmFilePointer, "SUB\n");
                    break;

                case MUL:

                    compileNode(treeBufferPointer, root->left, asmFilePointer);
                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    fprintf(asmFilePointer, "MUL\n");
                    break;

                case DIV:

                    compileNode(treeBufferPointer, root->left, asmFilePointer);
                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    fprintf(asmFilePointer, "DIV\n");
                    break;

                case ASSIGNMENT:

                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    fprintf(asmFilePointer, "POP [BX + %zu]\n", root->left->data.varIndex);//TODO magic 1000
                    break;

                case SEMICOLON:

                    compileNode(treeBufferPointer, root->left, asmFilePointer);
                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    break;

                case IF:
                    {
                        compileNode(treeBufferPointer, root->left, asmFilePointer);
                        fprintf(asmFilePointer, "PUSH 0\n");
                        fprintf(asmFilePointer, "JE :%d\n", labelNumber);
                        int lastLabelNumber = labelNumber;
                        labelNumber++;
                        compileNode(treeBufferPointer, root->right, asmFilePointer);
                        fprintf(asmFilePointer, ":%d\n", lastLabelNumber);
                        break;
                    }

                case FUNC:

                    fprintf(asmFilePointer, ":%s\n", tableNamesGet(&variableTable, root->left->data.varIndex));
                    compileNode(treeBufferPointer, root->left->left, asmFilePointer);
                    compileNode(treeBufferPointer, root->left->right, asmFilePointer);
                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    break;

                case PARAM:

                    fprintf(asmFilePointer, "POP [BX + %zu]\n", root->left->data.varIndex);
                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    break;

                case CALL:

                    compileNode(treeBufferPointer, root->left->left, asmFilePointer);

                    fprintf(asmFilePointer, "PUSH %zu\n", variableTable.size);
                    fprintf(asmFilePointer, "PUSH BX\n");
                    fprintf(asmFilePointer, "ADD\n");
                    fprintf(asmFilePointer, "POP BX\n");

                    fprintf(asmFilePointer, "CALL :%s\n", tableNamesGet(&variableTable, root->left->data.varIndex));

                    fprintf(asmFilePointer, "PUSH BX\n");
                    fprintf(asmFilePointer, "PUSH %zu\n", variableTable.size);
                    fprintf(asmFilePointer, "SUB\n");
                    fprintf(asmFilePointer, "POP BX\n");
                    break;

                case CALL_PARAM:

                    compileNode(treeBufferPointer, root->right, asmFilePointer);
                    fprintf(asmFilePointer, "PUSH [BX + %zu]\n", root->left->data.varIndex);
                    break;

                case RETURN:

                    compileNode(treeBufferPointer, root->left, asmFilePointer);
                    fprintf(asmFilePointer, "RET\n\n");
                    break;

                case IN:

                    compileNode(treeBufferPointer, root->left, asmFilePointer);
                    fprintf(asmFilePointer, "IN_OF\n");
                    break;

                case OUT:

                    compileNode(treeBufferPointer, root->left, asmFilePointer);
                    fprintf(asmFilePointer, "OUT_OF\n");
                    break;

                default:

                    break;
            }

            break;

        default:

            break;
    }

    return;
}
