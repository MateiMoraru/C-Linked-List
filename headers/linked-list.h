#ifndef BOOL_DEFINED
#define BOOL_DEFINED

#define bool int
#define true 1
#define false 0

#endif

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdio.h>
#include <stdlib.h>

typedef void (*print_func)(void* value, const char* prefix); // thanks gpt

typedef struct Node
{
    struct Node* next;
    void* value;
} Node;


typedef struct
{
    struct Node* head;
    struct Node* back;
    int size;
    int capacity;
} List;


List* list_create_list(int capacity)
{
    List* list = malloc(sizeof(List));
    if (!list)
    {
        printf("List failed to mallo\n");
        return NULL;
    }

    list->capacity = capacity;
    list->size = 0;
    
    list->head = malloc(sizeof(Node));
    if (!list->head)
    {
        printf("List failed to mallo\n");
        return NULL;
    }
    list->head->next = NULL;
    list->head->value = NULL;
    
    list->back = list->head;

    return list;
}

bool list_push_back(List* list, void* value)
{
    if (list->size >= list->capacity)
    {
        printf("List index out of range\n");
        return false;
    }

    Node* new_node = malloc(sizeof(Node));
    if (!new_node)
    {
        printf("List couldnt malloc for new node\n");
        return false;
    }

    new_node->value = value;
    new_node->next = NULL;

    list->back->next = new_node;
    list->back = new_node;
    list->size++;

    return true;
}


void* list_get(List* list, int index)
{
    if (index < 0)
    {
        printf("List index is negative\n");
        return NULL;
    }
    if (index >= list->size)
    {
        printf("List index out of range");
        return NULL;
    }
    Node* addr = list->head->next;

    for (int i = 0; i < index; i++)
    {
        addr = addr->next;
    }

    return addr->value;
}

bool list_pop_back(List* list)
{
    if (list->size == 0)
    {
        printf("List is empty\n");
        return false;
    }
    Node* addr = list->head;

    while (addr->next != list->back)
    {
        addr = addr->next;
    }

    free(list->back);
    addr->next = NULL;
    list->back = addr;
    list->size--;

    return true;
}


void list_print(List* list, print_func print, bool show_index, const char* str)
{
    for (int i = 0; i < list->size; i++)
    {
        void* val = list_get(list, i);

        char buffer[128];
        if (show_index)
            snprintf(buffer, sizeof(buffer), "%d: %s", i, str);
        else
            snprintf(buffer, sizeof(buffer), "%s", str);

        print(val, buffer);
    }
}

void list_print_int(void* value, const char* prefix)
{
    printf("%s%d\n", prefix, (int)(intptr_t)value);
}

void list_print_str(void* value, const char* prefix)
{
    printf("%s%s\n", prefix, (char*)value);
}

#endif