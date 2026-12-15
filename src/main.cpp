#include "../include/tree.h"
#include "../include/language.h"
#include "../include/DSL.h"

tableNames variableTable  = {};
tableNames functionsTable = {};

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        return 1;
    }

    if (fileOpening(&logFile, "logs/logger.htm", "w") == 1)
    {
        return 1;
    }

    fprintf(logFile, "<pre>\n");
    tableNamesInit(&variableTable);
    tableNamesInit(&functionsTable);

    treeNode_t *root = lexicalAnalysis(argv[1]);
    treePrint(root, "files/output.txt");
    compileToAsm("files/output.txt", root, argv[2]);

    destroyTree(root);
    tableNamesDestroy(&variableTable);
    tableNamesDestroy(&functionsTable);
    closeFile(&logFile);


    return 0;
}
