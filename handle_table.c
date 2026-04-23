#include <stdio.h>

#define MAX_HANDLES 100

typedef struct {
    int handle;
    int fd;
} HandleEntry;

HandleEntry table[MAX_HANDLES];
int count = 0;
int next_handle = 1000;

// Create handle
int create_handle(int fd) {
    if (count >= MAX_HANDLES) return -1;

    int handle = next_handle++;
    table[count].handle = handle;
    table[count].fd = fd;
    count++;

    return handle;
}

// Get fd from handle
int get_fd(int handle) {
    for (int i = 0; i < count; i++) {
        if (table[i].handle == handle) {
            return table[i].fd;
        }
    }
    return -1;
}
