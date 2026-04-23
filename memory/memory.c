#include <stdio.h>
#include <sys/mman.h>
#include <string.h>

void log_nt(const char *msg);

// VirtualAlloc equivalent
void* NtAllocateVirtualMemory(size_t size) {
    log_nt("NtAllocateVirtualMemory called");

    void *ptr = mmap(NULL, size,
                     PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANONYMOUS,
                     -1, 0);

    if (ptr == MAP_FAILED) {
        perror("mmap failed");
        return NULL;
    }

    printf("[MAP] VirtualAlloc → mmap() = %p\n", ptr);
    return ptr;
}

// VirtualFree equivalent
int NtFreeVirtualMemory(void *ptr, size_t size) {
    log_nt("NtFreeVirtualMemory called");

    munmap(ptr, size);
    printf("[MAP] VirtualFree → munmap()\n");

    return 0;
}
