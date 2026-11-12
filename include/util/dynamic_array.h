#ifndef DYNAMICARRAY
#define DYNAMICARRAY

#include <stddef.h>


typedef struct DynamicArray {
    size_t length;
    size_t capacity;
    void** data;
} DynamicArray;

DynamicArray* init_darr(size_t capacity); 
void add_darr(DynamicArray* darr, void* value);
void free_darr(DynamicArray* darr);

#endif
