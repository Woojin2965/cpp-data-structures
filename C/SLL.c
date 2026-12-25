#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node* next;
}node;

typedef struct llist{
    node* head;
}llist;

// Create an empty int linked list.
llist* createLlist(void) {
    llist* result = malloc(sizeof(llist));
    result->head = NULL;
    return result;
}

// Adding an integer to start and end.
void addFront(llist* lst, int val) {
    node* add = malloc(sizeof(node));
    add->data = val;
    add->next = NULL;

    if (lst->head == NULL) {
        lst->head = add;
        return;
    } else {
        add->next = lst->head;
        lst->head = add;
        return;
    }
}

void addEnd(llist* lst, int val) {
    node* add = malloc(sizeof(node));
    add->data = val;
    add->next = NULL;

    if (lst->head == NULL) {
        lst->head = add;
        return;
    }
    node* cur = lst->head;
    while (cur != NULL) {
        if (cur -> next == NULL) {
            cur->next = add;
            return;
        }
        cur = cur->next;
    }
}

// Removing node from start and end.
void removeFront(llist* lst) {
    if (lst->head == NULL) {
        return;
    }
    
    node* cur = lst->head;
    if (cur->next != NULL) {
        lst->head = cur->next;
        free(cur);
    } else {
        lst->head = NULL;
        free(cur);
    }
}

void removeLast(llist* lst) {
    if (lst->head == NULL) {
        return;
    }

    node* cur = lst->head;
    node* prev = NULL;
    if (cur->next == NULL) {
        lst->head = NULL;
        free(cur);
        return;
    }
    while(cur->next != NULL) {
        prev = cur;
        cur = cur->next;
    }
    prev->next = NULL;
    free(cur);
}

// Removing all duplicates
void removeDuplicates(llist* lst) {
    if(lst->head == NULL) {
        return;
    }
    
    node* pivot = lst->head;
    node* cur = NULL;
    node* prev = NULL;
    while (pivot != NULL) {
        prev = pivot;
        cur = prev->next;
        while (cur != NULL) {
            if (pivot->data == cur->data) {
                node* next = cur->next;
                prev->next = next;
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
void sort(llist* lst) {
    if (lst->head == NULL) {
        return;
    }

    node* cur = lst->head;
    while (cur != NULL) {

        cur = cur->next;
    }
}

// Printing the list.
void print(llist* lst) {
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
int checkSort(llist* lst) {
    if (lst->head == NULL) {
        return 1;
    }

    node* cur = lst->head;
    node* prev = NULL;
    while(cur->next != NULL) {
        prev = cur;
        cur = cur->next;
        if (prev->data > cur->data) {
            return -1;
        }
    }
    return 1;
}

// Reversing the list.
void reverse(llist* lst) {
    if (lst->head == NULL || lst->head->next == NULL) {
        return;
    }

    node* cur = lst->head;
    node* prev = NULL;
    node* next = cur->next;
    // cur->next != next, since cur->next points prev after the loop! -> inifinite loop if while (cur->next != NULL)
    while(next != NULL) {
        prev = cur;
        cur = next; 
        next = cur->next;
        if (prev == lst->head) {
            prev->next = NULL;
        }
        cur->next = prev;
    }
    lst->head = cur;
}


// Destroying the list.
void destroyLlist(llist* lst) {
    if (lst->head == NULL) {
        free(lst);
        return;
    }

    node* cur = lst->head;
    node* prev = NULL;
    while (cur != NULL) {
        prev = cur;
        cur = cur->next;
        free(prev);
    }
    free(lst);
}

// Searching for an integer in the list.
// After reviewing binary search.