#include <stdio.h>
#include <stdlib.h>

// why int or double? what about float/linked list of linked list?
// type-agnostic linked list! == general list!
// trade-off between compile-time safety and reusability.

typedef struct node{
    void* data;
    struct node* next;
}node;

typedef struct glist{
    node* head;
}glist;

// Creates an empty list.
glist* glistCreate(void) {
    glist* result = malloc(sizeof(glist));
    result -> head = NULL;
    return result;
}

// Adds a node storing elem at the front of the list.
void glist_addToFront(glist* lst, void* elem) {
    node* add = malloc(sizeof(node));
    add->data = elem;
    add->next = NULL;
    if (lst->head != NULL) {
        add->next = lst->head;
    } 
    lst->head = add;
}

// Adds a node storing elem in sorted order.
// Assume it is already sorted.
// Since user decides type of elem, we have to get the function by argument!
// retrun_type (*function name) (function's_arguments) -> pointer of function.
void glist_addInOrder(glist* lst, void* elem, int (*cmp) (void*, void*)) {
    node* add = malloc(sizeof(node));
    add->data = elem;
    add->next = NULL;
    if (lst->head == NULL) {
        lst->head = add;
        return;
    }

    node* cur = lst->head;
    node* prev = NULL;
    while (cur != NULL) {
        if ((*cmp)(add->data, cur->data) <= 0) {
            if (prev == NULL) {
            add->next = lst->head;
            lst->head = add;
            return;
            }
            prev->next = add;
            add->next = cur;
            return;
        }
        if (cur->next == NULL) {
            cur->next = add;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

// We do not know the element type, therefore we do not know 
// how to properly free the memory block.
// Ex) free(elem) but elem can be struct that have more elements.
void glist_delete(glist* lst, void (*kill) (void*)) {
    if(lst->head == NULL) {
        free(lst);
        return;
    }

    node* cur = lst->head;
    node* prev = NULL;
    while(cur != NULL) {
        prev = cur;
        cur = cur->next;
        kill(prev->data);
        free(prev);
    }
    free(lst);
}

// Returns the length of glist.
int glist_length(glist* lst) {
    int count = 0;
    if (lst->head == NULL) {
        return count;
    } 
    
    node* cur = lst->head;
    while (cur != NULL) {
        ++count;
        cur = cur->next;
    }

    return count;
}

// Pre is n <= length
// Returns a pointer to the nth elemnet's data
void* glist_ethElem(glist* lst, int n) {
    if (lst->head == NULL) {
        return NULL;
    }
    node* cur = lst->head;
    for (int i = 1; i < n; ++i) {
        cur = cur->next;
    }

    return cur->data;
}

// Returns a deep copy of lst
glist* glist_copy(glist* lst, void* (*cpy)(void*)) {
    if (lst->head == NULL) {
        return glistCreate();
    }
    node* cur = lst->head;

    glist* result = glistCreate();
    node* last = NULL;
    while (cur != NULL) {
        node* temp = malloc(sizeof(node));
        temp->data = cpy(cur->data);
        if (result->head == NULL) {
            result->head = temp;
            temp->next = NULL;
        } else {
            last->next = temp;
            temp->next = NULL;
        }
        last = temp;
        cur = cur->next;
    }
    return result;
}

// User
// return negative if a < b, 0 if equal, if positive if a > b
int cmp_double(void* a, void* b){
    double* x = a;
    double* y = b;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

// User
int main(void) {

    return 0;    
}


