#include "arraylist.h"

// allocates memory for a arraylist_t struct with specified capacity
void list_constructor(arraylist_t *list, size_t capacity)
{
    list->data = malloc(sizeof(void *) * capacity);
    list->size = 0;
    list->capacity = capacity;
}

// de-allocates arraylist_t memory
void list_destructor(arraylist_t *list)
{
    free(list->data);
}

// extracts list element at specified index
// return NULLPTR if index out-of-bounds
void *list_get(arraylist_t *list, uint64_t index)
{
    // out-of-bounds check
    if(index < 0 || index >= list->size)
    {
        return NULL;
    }
    // return
    return list->data[index];
}

// sets list element at specified index
// return false if index out-of-bounds
bool list_set(arraylist_t *list, uint64_t index, void *data)
{
    // out-of-bounds check
    if(index < 0 || index >= list->size)
    {
        return false;
    }
    // set
    list->data[index] = data;
    return true;
}

// adds the data to the end of the list
// if list has reached its capacity, resize it
void list_push_back(arraylist_t *list, void *data)
{
    // capacity check
    if(list->size == list->capacity)
    {
        list_resize(list);
    }
    // push
    list->data[list->size] = data;
    list->size++;
}

// adds specified data at the specified index
// check for out-of-bounds
// rest of the list is re-adjusted to maintain order
bool list_add(arraylist_t *list, uint64_t index, void *data)
{
    // out-of-bounds check
    if(index < 0 || index >= list->size)
    {
        return false;
    }
    // capacity check
    if(list->size == list->capacity)
    {
        list_resize(list);
    }
    // move elements forward until reach the index
    for(int i = list->size; i >= index; i--)
    {
        list->data[i] = list->data[i - 1];
    }
    list->data[index] = data;
    list->size++;
    return true;
}

bool list_delete(arraylist_t *list, uint64_t index)
{
    // out-of-bounds check
    if(index < 0 || index >= list->size)
    {
        return false;
    }
    // decrement size (indicates removal)
    list->size--;
    // move elements backward starting from the index
    // this effectively deletes the element
    for(int i = index; i < list->size; i++)
    {
        list->data[i] = list->data[i + 1];
    }
    return true;
}

// resizes the list when it reaches the capacity by doubling it
void list_resize(arraylist_t *list)
{
    // reallocate memory with double the capacity
    list->data = realloc(list->data, sizeof(void *) * list->capacity * 2);
}

// returns current amount of elements in the list
size_t list_size(arraylist_t *list)
{
    return list->size;
}

// returns the current capacity of the list
size_t list_cap(arraylist_t *list)
{
    return list->capacity;
}

// indicates if a list is empty (aka has 0 elements)
bool list_empty(arraylist_t *list)
{
    return !list->size;
}



