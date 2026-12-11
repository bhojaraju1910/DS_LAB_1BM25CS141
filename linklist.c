#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int val) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    if (!n) exit(1);
    n->data = val;
    n->next = NULL;
    return n;
}

struct Node* insFirst(struct Node* h, int val) {
    struct Node* n = createNode(val);
    n->next = h;
    return n;
}

struct Node* insEnd(struct Node* h, int val) {
    struct Node* n = createNode(val);
    if (!h) return n;
    struct Node* t = h;
    while (t->next) t = t->next;
    t->next = n;
    return h;
}

struct Node* insPos(struct Node* h, int val, int pos) {
    if (pos < 1) return h;
    if (pos == 1) return insFirst(h, val);
    struct Node* t = h;
    for (int i = 1; i < pos - 1 && t; i++) t = t->next;
    if (!t) return insEnd(h, val);
    struct Node* n = createNode(val);
    n->next = t->next;
    t->next = n;
    return h;
}

struct Node* delFirst(struct Node* h) {
    if (!h) return NULL;
    struct Node* t = h->next;
    free(h);
    return t;
}

struct Node* delLast(struct Node* h) {
    if (!h) return NULL;
    if (!h->next) { free(h); return NULL; }
    struct Node* t = h;
    while (t->next->next) t = t->next;
    free(t->next);
    t->next = NULL;
    return h;
}

struct Node* delSpec(struct Node* h, int val) {
    if (!h) return NULL;
    if (h->data == val) return delFirst(h);
    struct Node* t = h;
    while (t->next && t->next->data != val) t = t->next;
    if (!t->next) return h;
    struct Node* n = t->next;
    t->next = t->next->next;
    free(n);
    return h;
}

void disp(struct Node* h) {
    while (h) {
        printf("%d -> ", h->data);
        h = h->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* h = NULL;

    printf("Ins First:\n");
    h = insFirst(h, 10); disp(h);

    printf("Ins End:\n");
    h = insEnd(h, 30); disp(h);

    printf("Ins Pos 2:\n");
    h = insPos(h, 20, 2); disp(h);

    printf("Del First:\n");
    h = delFirst(h); disp(h);

    printf("Del Last:\n");
    h = delLast(h); disp(h);

    printf("Ins End:\n");
    h = insEnd(h, 40); h = insEnd(h, 50); disp(h);

    printf("Del Spec (40):\n");
    h = delSpec(h, 40); disp(h);

    while(h) h = delFirst(h);
    return 0;
}
