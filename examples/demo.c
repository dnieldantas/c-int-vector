#include <stdio.h>
#include "vector.h"

void print_vector(Vector *v) {
    printf("[");
    for (int i = 0; i < v->size; i++) {
        printf("%d", *get(v, i));
        if (i < v->size - 1) printf(", ");
    }
    printf("]\n");
}

int main(void) {
    Vector v;
    init(&v);

    // starting list
    printf("Starting list:\n");
    push_back(&v, 10);
    push_back(&v, 20);
    push_back(&v, 30);
    push_back(&v, 40);
    print_vector(&v);

    // push_back
    printf("\n-- push_back(50) --\n");
    push_back(&v, 50);
    print_vector(&v);

    // pop_back
    printf("\n-- pop_back --\n");
    pop_back(&v);
    print_vector(&v);

    // insert
    printf("\n-- insert(v[0], 5) --\n");
    insert(&v, 0, 5);
    print_vector(&v);

    printf("\n-- insert(v[2], 15) --\n");
    insert(&v, 2, 15);
    print_vector(&v);

    // remove_index
    printf("\n-- remove_index(0) --\n");
    remove_index(&v, 0);
    print_vector(&v);

    printf("\n-- remove_index(4) --\n");
    remove_index(&v, 4);
    print_vector(&v);

    // get
    printf("\n-- get(2) --\n");
    printf("v[2] = %d\n", *get(&v, 2));

    // reduce_capacity
    printf("\n-- reduce_capacity --\n");
    Vector r;
    init_cap(&r, 100);
    push_back(&r, 1);
    push_back(&r, 2);
    printf("before: size = %d, cap = %d, data = ", r.size, r.cap);
    print_vector(&r);
    reduce_capacity(&r);
    printf("after:  size = %d, cap = %d, data = ", r.size, r.cap);
    print_vector(&r);
    free_vector(&r);

    // free_vector
    printf("\n-- free_vector --\n");
    free_vector(&v);
    printf("freed. data = %p, size = %d, cap = %d\n", (void *)v.data, v.size, v.cap);

    return 0;
}