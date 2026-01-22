#include <stdint.h>

#include "linked-list.h"

int main()
{
    List* list = list_create_list(10);
    for (int i = 0; i < 10; i++)
        list_push_back(list, (void*)(intptr_t)i);

    list_print(list, list_print_int, true, "value ");

    return 0;
}