#include <stdio.h>
#include <string.h>

int NtCreateFile(const char *filename);
int NtWriteFile(int handle, const char *data);
int NtReadFile(int handle);

void* NtAllocateVirtualMemory(size_t size);
void load_pe(const char *filename);
int NtFreeVirtualMemory(void *ptr, size_t size);
int main() {
    printf("Mini NT Layer Demo (Handle System)\n");

    int h1 = NtCreateFile("test1.txt");
    NtWriteFile(h1, "Hello File 1\n");
    NtReadFile(h1);

    int h2 = NtCreateFile("test2.txt");
    NtWriteFile(h2, "Hello File 2\n");
    NtReadFile(h2);

// Memory test
void *mem = NtAllocateVirtualMemory(1024);

if (mem) {
    strcpy(mem, "Hello Memory Layer!");
    printf("Memory Content: %s\n", (char*)mem);

    NtFreeVirtualMemory(mem, 1024);
}
load_pe("test.exe");
    return 0;
}
