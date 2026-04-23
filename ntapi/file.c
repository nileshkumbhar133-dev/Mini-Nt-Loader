#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

// external functions
void log_nt(const char *msg);
int create_handle(int fd);
int get_fd(int handle);

// NtCreateFile
int NtCreateFile(const char *filename) {
    log_nt("NtCreateFile called");

    int fd = open(filename, O_RDWR | O_CREAT, 0644);
    if (fd < 0) {
        perror("open failed");
        return -1;
    }

    int handle = create_handle(fd);
    printf("[MAP] NtCreateFile → open() = fd %d, handle %d\n", fd, handle);

    return handle;
}

// NtWriteFile
int NtWriteFile(int handle, const char *data) {
    log_nt("NtWriteFile called");

    int fd = get_fd(handle);
    if (fd < 0) {
        printf("Invalid handle\n");
        return -1;
    }

    write(fd, data, strlen(data));
    printf("[MAP] NtWriteFile → write()\n");

    return 0;
}

// NtReadFile
int NtReadFile(int handle) {
    log_nt("NtReadFile called");

    int fd = get_fd(handle);
    if (fd < 0) {
        printf("Invalid handle\n");
        return -1;
    }

    lseek(fd, 0, SEEK_SET); // 🔥 fix previous issue

    char buffer[100];
    int n = read(fd, buffer, sizeof(buffer)-1);
    buffer[n] = '\0';

    printf("[MAP] NtReadFile → read(): %s\n", buffer);

    return 0;
}
