#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    double coeff;
    int deg;
    struct node* next;
}node;

typedef struct poly{
    node* head;
}poly;

// Creates a null polynomial
poly* polyCreate(void){
    poly* result = malloc(sizeof(poly));
    result->head = NULL;
    return result;
}

// Delete a polynomial
// what if we got poly p as the argument?
// -> cannot, since it will end up making copy.
void polyDelete(poly* p){
    if (p->head == NULL) {
        free(p);
        return;
    }
    node* cur = p->head;
    node* prev = NULL;
    while (cur != NULL) {
        prev = cur;
        cur = cur->next;
        free(prev);
    }
    free(p);
}

// Evaluate poly (how to make poly* p as constant? since it shouldnt be changed.)
double polyEval(poly* p, double x) {
    if (p->head == NULL) {
        return 0;
    }
    node* cur = p->head;
    double total = 0;
    double temp = 1;
    int i = 0;
    while (cur != NULL) {
        for (i = 0; i < cur->deg; ++i) {
            temp *= x;
        }
        temp *= cur->coeff;
        total += temp;
        temp = 1;
        cur = cur->next;
    }
    return total;
}

poly* polySetCoeff(poly* p, int deg, double coeff) {
    node* add = malloc(sizeof(node));
    add->coeff = coeff;
    add->deg = deg;
    add->next = NULL;

    if (p->head == NULL) {
        p->head = add;
        return p;
    }

    node* cur = p->head;
    node* prev = NULL;
    while (cur != NULL) {
        if (deg > cur->deg) {
            if (prev == NULL) {
                add->next = cur;
                p->head = add; 
                return p;
            } else {
                prev->next = add; 
                add->next= cur;
                return p;
            }
        }
        if (cur->next == NULL) {
            cur->next = add; 
            return p;
        }
        prev = cur;
        cur = cur->next;
    }
}

// Returns the largest degree
int polyDegree(poly* p) {
    if (p->head == NULL) {
        return 0;
    }

    return p->head->deg;
}

// Returns a deep copy of the polynomial;
poly* polyCopy(poly* p) {
    poly* result = polyCreate();

    if (p->head == NULL) {
        result->head = NULL;
        return result;
    }

    node* cur = p->head;
    node* last = NULL;

    while(cur != NULL) {
        node* temp = malloc(sizeof(node));
        temp->coeff = cur->coeff;
        temp->deg = cur->deg;
        temp->next = NULL;
        if (result->head == NULL) {
            result->head= temp;
        } else {
            last->next = temp;
        }
        last = temp;
        cur = cur->next;
    }

    return result;
}

poly* shallowCopy(poly* p) {
    poly* result = polyCreate();
    if (p->head == NULL) {
        result->head = NULL;
        return result;
    }

    result->head = p->head;
    return result;
}