#include <assert.h>
#include "arraylist.h"

void test_list_construction();
void test_list_functionality();

// tests for arraylist functionality
int main()
{
    test_list_construction();
    test_list_functionality();
    return 0;
}

void test_list_construction()
{
    arraylist_t list;
    list_constructor(&list, 10);
    assert(list_size(&list) == 0);
    assert(list_cap(&list) == 10);
    assert(list_empty(&list));
    list_destructor(&list);
    printf("test_list_construction --> PASSED\n");
}

void test_list_functionality()
{
    arraylist_t list;
    list_constructor(&list, 3);
    int val1 = 0, val2 = 1, val3 = 2;
    list_push_back(&list, &val1);
    list_push_back(&list, &val2);
    list_push_back(&list, &val3);
    assert(list_get(&list, -1) == NULL);
    assert(*((int *) list_get(&list, 0)) == 0);
    assert(*((int *) list_get(&list, 1)) == 1);
    assert(*((int *) list_get(&list, 2)) == 2);
    assert(list_get(&list, 3) == NULL);
    list_set(&list, 2, &val1);
    assert(*((int *) list_get(&list, 2)) == 0);
    list_resize(&list);
    list_add(&list, 2, &val3);
    assert(*((int *) list_get(&list, 0)) == 0);
    assert(*((int *) list_get(&list, 1)) == 1);
    assert(*((int *) list_get(&list, 2)) == 2);
    assert(*((int *) list_get(&list, 3)) == 0);
    list_delete(&list, 2);
    assert(*((int *) list_get(&list, 0)) == 0);
    assert(*((int *) list_get(&list, 1)) == 1);
    assert(*((int *) list_get(&list, 2)) == 0);
    list_destructor(&list);
    printf("test_list_functionality --> PASSED\n");
}