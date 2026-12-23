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

// Removing integer from start and end.
void removeInt(llist* lst) {
    if (lst->head == NULL) {
        return;
    }


}

// Removing all duplicates
void removeDuplicates(llist* lst) {
    if (lst->head == NULL) {
        return;
    }

    node* cur = lst->head;
    node* prev = NULL;
    while(cur->next != NULL) {
        prev = cur;
        cur = cur->next;
        if (prev->data == cur->data) {
            free(prev);
            lst->head = cur;
        }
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