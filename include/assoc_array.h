#ifndef __ASSOC_ARRAY_HPP__
#define __ASSOC_ARRAY_HPP__

#include <stddef.h>

struct assoc_array
{
    char** keys;
    char** vals;
    size_t size;
    size_t capacity;
};

// true on success, false on failure
bool array_init(struct assoc_array* array);

void array_cleanup(struct assoc_array* array);

void insert(struct assoc_array* array, const char* key, const char* val);

char* get(struct assoc_array* array, const char* key);

#endif //__ASSOC_ARRAY_HPP__
