#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define DEFAULT_SIZE    10

typedef struct 
{
    void **data;        // type agnostic data
    size_t size;        // # of elements in list
    size_t capacity;    // current capacity of elements
}
arraylist_t;

// functions
void list_constructor(arraylist_t *list, size_t capacity);
void list_destructor(arraylist_t *list);
void *list_get(arraylist_t *list, uint64_t index);
bool list_set(arraylist_t *list, uint64_t index, void *data);
void list_push_back(arraylist_t *list, void *data);
bool list_add(arraylist_t *list, uint64_t index, void *data);
bool list_delete(arraylist_t *list, uint64_t index);
void list_resize(arraylist_t *list);
size_t list_size(arraylist_t *list);
size_t list_cap(arraylist_t *list);
bool list_empty(arraylist_t *list);

#endif