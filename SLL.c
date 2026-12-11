#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *h1 = NULL;
struct Node *h2 = NULL;

void ins(int data) {
    struct Node *n = (struct Node*)malloc(sizeof(struct Node));
    n->data = data;
    n->next = NULL;
    if (h1 == NULL) {
        h1 = n;
        return;
    }
    struct Node *t = h1;
    while (t->next != NULL) {
        t = t->next;
    }
    t->next = n;
}

void del(int pos) {
    if (h1 == NULL) return;
    struct Node *t = h1;
    if (pos == 1) {
        h1 = h1->next;
        free(t);
        return;
    }
    for (int i = 1; t != NULL && i < pos - 1; i++) {
        t = t->next;
    }
    if (t == NULL || t->next == NULL) return;
    struct Node *nxt = t->next->next;
    free(t->next);
    t->next = nxt;
}

void disp(struct Node *h) {
    struct Node *t = h;
    if (t == NULL) {
        printf("Empty\n");
        return;
    }
    while (t != NULL) {
        printf("%d -> ", t->data);
        t = t->next;
    }
    printf("NULL\n");
}

void cnt(struct Node *h) {
    int c = 0;
    struct Node *t = h;
    while (t != NULL) {
        c++;
        t = t->next;
    }
    printf("Count: %d\n", c);
}

void srch(struct Node *h, int key) {
    struct Node *t = h;
    int p = 1;
    while (t != NULL) {
        if (t->data == key) {
            printf("%d found at %d\n", key, p);
            return;
        }
        t = t->next;
        p++;
    }
    printf("%d not found\n", key);
}

struct Node* rev(struct Node *h) {
    struct Node *p = NULL, *c = h, *n = NULL;
    while (c != NULL) {
        n = c->next;
        c->next = p;
        p = c;
        c = n;
    }
    return p;
}

struct Node* sort(struct Node *h) {
    if (h == NULL) return h;
    int swp;
    struct Node *p1, *lp = NULL;
    do {
        swp = 0;
        p1 = h;
        while (p1->next != lp) {
            if (p1->data > p1->next->data) {
                int temp = p1->data;
                p1->data = p1->next->data;
                p1->next->data = temp;
                swp = 1;
            }
            p1 = p1->next;
        }
        lp = p1;
    } while (swp);
    return h;
}

struct Node* cat(struct Node *h1, struct Node *h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;
    struct Node *t = h1;
    while (t->next != NULL) {
        t = t->next;
    }
    t->next = h2;
    return h1;
}

int main() {
    ins(40);
    ins(10);
    ins(30);
    ins(20);

    printf("List 1: ");
    disp(h1);

    printf("Deleting element at position 3:\n");
    del(3);
    disp(h1);

    cnt(h1);

    srch(h1, 10);

    h1 = sort(h1);
    printf("Sorted: ");
    disp(h1);

    h1 = rev(h1);
    printf("Reversed: ");
    disp(h1);

    struct Node *n5 = (struct Node*)malloc(sizeof(struct Node));
    n5->data = 50; n5->next = NULL; h2 = n5;
    struct Node *n6 = (struct Node*)malloc(sizeof(struct Node));
    n6->data = 60; n6->next = NULL; h2->next = n6;

    printf("List 2: ");
    disp(h2);

    h1 = cat(h1, h2);
    printf("Concatenated: ");
    disp(h1);

    return 0;
}
