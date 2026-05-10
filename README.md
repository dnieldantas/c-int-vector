# vector.c

A dynamic integer array in C, inspired by C++'s `std::vector<int>`.
Handles automatic resizing, insertion, removal, and memory management — no external dependencies.

## Project layout
```
vector/
├── include/
│   └── vector.h        # public API
├── src/
│   └── vector.c        # implementation
├── examples/
│   └── demo.c          # usage demo
└── Makefile
```

## Getting started

```bash
git clone https://github.com/<your-username>/vector.git
cd vector
make
```

## Usage

```c
#include "vector.h"

int main(void) {
    Vector v;
    init(&v);

    push_back(&v, 10);
    push_back(&v, 20);
    push_back(&v, 30);   // [10, 20, 30]

    insert(&v, 1, 99);   // [10, 99, 20, 30]
    remove_index(&v, 0); // [99, 20, 30]

    int *value = get(&v, 1);
    if (value) *value = 42;  // [99, 42, 30]

    pop_back(&v);        // [99, 42]

    free_vector(&v);
    return 0;
}
```

## Functions

| Function | Description |
|---|---|
| `init(v)` | Initialise an empty vector |
| `init_cap(v, cap)` | Initialise with a pre-allocated capacity |
| `push_back(v, value)` | Append to the end |
| `pop_back(v)` | Remove the last element |
| `get(v, i)` | Returns a pointer to element at index `i`, or `NULL` if out of bounds |
| `insert(v, i, value)` | Insert at position `i`, shifting elements right |
| `remove_index(v, i)` | Remove at position `i`, shifting elements left |
| `reduce_capacity(v)` | Shrink backing array when less than 10% is used |
| `free_vector(v)` | Release all memory and reset to zero state |

## Memory & growth policy

- **Growth:** capacity doubles when the array is full, starting from 1 if initialised with `init`
- **Shrink:** `reduce_capacity` triggers when `size <= cap / 10`, setting new capacity to `size * 2`
