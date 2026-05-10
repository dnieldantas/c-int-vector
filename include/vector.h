#pragma once

typedef struct 
{
    int *data;
    int size;
    int cap;
} Vector;

void init(Vector *v);
void init_cap(Vector *v, int initial_cap);
void push_back(Vector *v, int value);
void pop_back(Vector *v);
int *get(Vector *v, int index);
void insert(Vector *v, int index, int value);
void remove_index(Vector *v, int index);
void reduce_capacity(Vector *v);
void free_vector(Vector *v);