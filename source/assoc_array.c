#include "assoc_array.h"

#include <stdlib.h>
#include <string.h>

// true on success, false on failure
bool array_init(struct assoc_array* array)
{
    array->keys = (char**) malloc(10 * sizeof(char*));
    array->vals = (char**) malloc(10 * sizeof(char*));
    if (array->keys == nullptr || array->vals == nullptr)
    {
        return false;
    }

    array->size = 0;
    array->capacity = 2;
    return true;
}

void array_cleanup(struct assoc_array* array)
{
    for (size_t i = 0; i < array->size; i++)
    {
        free(array->keys[i]);
        free(array->vals[i]);
    }
    free(array->keys);
    free(array->vals);
}

void insert(struct assoc_array* array, const char* key, const char* val)
{
    for (size_t i = 0; i < array->size; i++)
    {
        if (strcmp(array->keys[i], key) == 0)
        {
            // should set an error, but this isn't production code
            return;
        }
    }

    // check cap and resize if necessary
    if (array->size == array->capacity)
    {
        array->capacity *= 2;
        char** temp_keys = array->keys;
        char** temp_vals = array->vals;
        array->keys = (char**) malloc(array->capacity * sizeof(char*));
        array->vals = (char**) malloc(array->capacity * sizeof(char*));
        memcpy(array->keys, temp_keys, array->size * sizeof(char*));
        memcpy(array->vals, temp_vals, array->size * sizeof(char*));
        free(temp_keys);
        free(temp_vals);
    }

    // append and increment size
    array->keys[array->size] = (char*) malloc((strlen(key) + 1) * sizeof(char));
    array->vals[array->size] = (char*) malloc((strlen(val) + 1) * sizeof(char));

    strcpy(array->keys[array->size], key); // allocated based off size+1 so safe without size
    strcpy(array->vals[array->size], val);
    array->size++;
}

char* get(struct assoc_array* array, const char* key)
{
    for (size_t i = 0; i < array->size; i++)
    {
        if (strcmp(array->keys[i], key) == 0)
        {
            return array->vals[i];
        }
    }
    return nullptr;
}
