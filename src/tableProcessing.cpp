#include "../include/tree.h"

const size_t INITIAL_CAPACITY = 8;

void tableNamesInit(tableNames *table)
{
    table->names = (char**)calloc(INITIAL_CAPACITY, sizeof(*(table->names)));

    table->size = 0;
    table->capacity = INITIAL_CAPACITY;

    return;
}

char **tableNamesRealloc(tableNames *table)
{
    char **newNames = (char**)realloc(table->names, table->capacity * 2 * sizeof(*(table->names)));

    table->capacity *= 2;

    return newNames;
}

int tableNamesAdd(tableNames *table, char *string)
{
    if (table->capacity <= table->size)
    {
        table->names = tableNamesRealloc(table);
    }

    for (size_t i = 0; i < table->size; i++)
    {
        if (strcmp(table->names[i], string) == 0)
        {
            free(string);
            return (int)i;
        }
    }

    table->names[table->size] = string;
    size_t index = table->size;
    table->size++;

    return (int)index;
}

const char *tableNamesGet(tableNames *table, size_t index)
{
    if (index <= table->size)
    {
        return table->names[index];
    }

    return NULL;
}

void tableNamesDestroy(tableNames *table)
{
    for (size_t i = 0; i < table->capacity; i++)
    {
        free(table->names[i]);
    }

    free(table->names);

    table->size = 0;
    table->capacity = 0;

    return;
}
