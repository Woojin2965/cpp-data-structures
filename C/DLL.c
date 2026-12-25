#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node* next;
    struct node* prev;
}node;

typedef struct dll{
    node* head;
}dll;

// Create an empty double linked list.
dll* createDll(void) {
    dll* result = malloc(sizeof(dll));
    result->head = NULL;
    return result;
}

// Adding an integer to start and end.
void addFront(dll* lst, int value) {
    node* add = malloc(sizeof(node));
    add->data = value;
    add->next = NULL;
    add->prev = NULL;

    if (lst->head == NULL) {
        lst->head = add;
    } else {
        add->next = lst->head;
        lst->head->prev = add;
        lst->head = add;
    }
}

void addEnd(dll* lst, int value) {
    node* add = malloc(sizeof(node));
    add->data = value;
    add->next = NULL;
    add->prev = NULL;

    if (lst->head == NULL) {
        lst->head = add;
        return;
    }

    node* cur = lst->head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = add;
    add->prev = cur;
}

// Removing node from start and end.
void removeFront(dll* lst) {
    if (lst->head == NULL) {
        return;
    }

    node* cur = lst->head;
    if (lst->head->next != NULL) {
        lst->head = lst->head->next;
        lst->head->prev = NULL;
        free(cur);
    } else {
        free(cur);
        lst->head = NULL;
    }
}

void removeEnd(dll* lst) {
    if (lst->head == NULL) {
        return;
    }

    node* cur = lst->head;
    if (lst->head->next == NULL) {
        free(cur);
        lst->head = NULL;
        return;
    }
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->prev->next = NULL;
    free(cur);
}

// Removing all duplicates
void removeDuplicates(dll* lst) {
    if (lst->head == NULL || lst->head->next == NULL) {
        return;
    }

    node* pivot = lst->head;
    node* cur = NULL;
    node* prev = NULL;
    while (pivot != NULL) {
        cur = pivot->next;
        prev = pivot;
        while (cur != NULL) {
            if (pivot->data == cur->data) {
                node* next = cur->next;
                prev->next = next;
                if (next != NULL) {
                next->prev = prev;
                }
                free(cur);
                cur = next;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        pivot = pivot->next;
    }
}

// Sorting the list.
// After reviewing insertion sort.

// Printing the list.
void print(dll* lst) {
    if (lst->head == NULL) {
        return;
    }

    node* cur = lst->head;
    while (cur != NULL) {
        printf("%d ", cur->data);
        cur = cur->next;
    }
}

// Checking if the list is sorted.
// Return -1 if False, 1 if True.
int checkSort(dll* lst) {
    if (lst->head == NULL) {
        return 0;
    }

    node* cur = lst->head;
    node* prev = NULL;
    while (cur->next != NULL) {
        prev = cur;
        cur = cur->next;
        if (prev->data > cur->data) {
            return -1;
        }
    }
    return 1;
}

// Reversing the list.
void reverse(dll* lst) {
    if (lst->head == NULL) {
        return;
    }

    node* cur = lst->head;

    while(cur != NULL) {
        node* next = cur->next;
        if (cur->next == NULL) {
            lst->head = cur;
        }
        cur->next = cur->prev;
        cur->prev = next;
        cur = next;
    }
}

// Destroying the list.
void destroy(dll* lst) {
    if (lst->head == NULL) {
        free(lst);
        return;
    }

    node* cur = lst->head;
    while (cur != NULL) {
        node* prev = cur;
        cur = cur->next;
        free(prev);
    }
    free(lst);
}

// Searching for an integer in the list.
// After reviewing binary search.

// Linear search, O(n).
// Return the index. If couldn't find, return -1;
int linSearch(dll* lst, int target) {
    if (lst->head == NULL) {
        return -1;
    }

    int index = 0;
    node* cur = lst->head;
    while (cur != NULL) {
        if (cur->data == target) {
            return index;
        }
        ++index;
        cur = cur->next;
    }
    return -1;
}

// Need to make shorter later, but somehow it works
void insert(dll* lst, int value, int index) {
    int len = 0;
    node* cur = lst->head;

    while (cur != NULL) {
        ++len;
        cur = cur->next;
    }

    if (len < index) {
        return;
    }

    node* add = malloc(sizeof(node));
    add->data = value;
    add->next = NULL;
    add->prev = NULL;

    node* prev = NULL;
    cur = lst->head;
    for (int i = 0; i < index; ++i) {
        prev = cur;
        cur = cur->next;
    }
    if (index == 0) {
        lst->head = add;
        add->next = cur;
        if (cur != NULL) {
            cur->prev = add;
        }
    } else if (index == len) {
        prev->next = add;
        add->prev = prev;
    } else{
        prev->next = add;
        cur->prev = add;
        add->next = cur;
        add->prev = prev;
    }
}