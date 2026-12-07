#ifndef FILE_UTILITY_H
#define FILE_UTILITY_H

#include <stdio.h>
#include <stdlib.h>

bool fileOpening(FILE **fp, const char *fileName, const char *fileFlag);
bool closeFile(FILE **fp);

#endif // FILE_UTILITY
