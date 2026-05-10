#include <stdio.h>
#include <stdlib.h>
#include "vector.h"

void init(Vector *v){
    v->data = NULL;
    v->size = 0;
    v->cap = 0;
}

void init_cap(Vector *v, int initial_cap){
    if (initial_cap == 0){
        v->data = NULL;
        v->cap = 0;
    }
    else {
        int *temp = malloc(initial_cap*sizeof(int));
        if (temp == NULL){
            fprintf(stderr, "[vector] Failed to allocate memory.\n");
            v->data = NULL;
            v->cap = 0;
        }
        else {
            v->data = temp;
            v->cap = initial_cap;
        }
    }
    v->size = 0;
}

void push_back(Vector *v, int value){
    if (v->cap > v->size){
        v->data[v->size] = value;
        v->size++;
    }
    else {
        int new_cap = 2 * v->cap;
        if (v->cap == 0){
            new_cap = 1;
        }
        int *temp = realloc(v->data, new_cap*sizeof(int));
        if (temp == NULL){
            fprintf(stderr, "[vector] Failed to allocate memory.\n");
            return;
        }
        else {
            v->cap = new_cap;
            v->data = temp;
            v->data[v->size] = value;
            v->size++;
        }
    }
}

void pop_back(Vector *v){
    if (v->size > 0) {
        v->size--;
    }
}

int* get(Vector *v, int index){
    if (index >= 0 && index < v->size){
        return v->data + index;
    }
    else {
        return NULL;
    }
}

void insert(Vector *v, int index, int value){
    if (index >= 0 && index <= v->size){
        if (v->size >= v->cap){
            int new_cap = 2 * v->cap;
            if (v->cap == 0){
                new_cap = 1;
            }
            int *temp = realloc(v->data, new_cap*sizeof(int));
            if (temp == NULL){
                fprintf(stderr, "[vector] Failed to allocate memory.\n");
                return;
            }
            else {
                v->cap = new_cap;
                v->data = temp;
            }
        }
        for (int i = v->size; i > index; i--){
            v->data[i] = v->data[i - 1];
        }
        v->data[index] = value;
        v->size++;
    }
    else {
        fprintf(stderr, "[vector] insert: invalid index %d (size=%d).\n", index, v->size);
        return;
    }
}

void remove_index(Vector *v, int index){
    if (index >= 0 && index < v->size){
        for (int i = index; i < v->size-1; i++){
            v->data[i] = v->data[i + 1];
        }
        v->size--;
    }
    else {
        fprintf(stderr, "[vector] remove_index: invalid index %d (size=%d).\n", index, v->size);
        return;
    }
}

void reduce_capacity(Vector *v){
    if (v->size <= v->cap / 10){
        int new_cap = v->size * 2;
        int *temp = realloc(v->data, new_cap * sizeof(int));
        if (temp == NULL){
            fprintf(stderr, "[vector] Failed to reallocate memory.\n");
            return;
        }
        else {
            v->cap = new_cap;
            v->data = temp;
        }
    }
}

void free_vector(Vector *v){
    free(v->data);
    init(v);
}