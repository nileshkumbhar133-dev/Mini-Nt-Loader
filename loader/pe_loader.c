#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>

// ================= DOS HEADER =================
typedef struct {
    uint16_t e_magic;
    uint8_t unused[58];
    uint32_t e_lfanew;
} IMAGE_DOS_HEADER;

// ================= FILE HEADER =================
typedef struct {
    uint16_t Machine;
    uint16_t NumberOfSections;
    uint32_t TimeDateStamp;
    uint32_t PointerToSymbolTable;
    uint32_t NumberOfSymbols;
    uint16_t SizeOfOptionalHeader;
    uint16_t Characteristics;
} IMAGE_FILE_HEADER;

// ================= OPTIONAL HEADER =================
typedef struct {
    uint16_t Magic;
    uint8_t junk1[14];
    uint32_t AddressOfEntryPoint;
    uint32_t BaseOfCode;
    uint64_t ImageBase;
} IMAGE_OPTIONAL_HEADER;

// ================= SECTION HEADER =================
typedef struct {
    uint8_t Name[8];
    uint32_t VirtualSize;
    uint32_t VirtualAddress;
    uint32_t SizeOfRawData;
    uint32_t PointerToRawData;
    uint32_t PointerToRelocations;
    uint32_t PointerToLinenumbers;
    uint16_t NumberOfRelocations;
    uint16_t NumberOfLinenumbers;
    uint32_t Characteristics;
} IMAGE_SECTION_HEADER;

// ================= LOADER =================
void load_pe(const char *filename) {
    printf("[LOADER] Loading EXE: %s\n", filename);

    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("file open failed");
        return;
    }

    // ===== DOS HEADER =====
    IMAGE_DOS_HEADER dos;
    fread(&dos, sizeof(dos), 1, file);

    if (dos.e_magic != 0x5A4D) {
        printf("❌ Not a valid EXE\n");
        fclose(file);
        return;
    }

    printf("✅ DOS Header OK\n");

    // ===== NT HEADER (CORRECT WAY) =====
    fseek(file, dos.e_lfanew, SEEK_SET);

    // Signature
    uint32_t signature;
    fread(&signature, 4, 1, file);

    if (signature != 0x4550) {
        printf("❌ Invalid PE\n");
        fclose(file);
        return;
    }

    printf("✅ NT Header OK (PE)\n");

    // File Header
    IMAGE_FILE_HEADER fileHeader;
    fread(&fileHeader, sizeof(fileHeader), 1, file);

    // Optional Header
    IMAGE_OPTIONAL_HEADER optionalHeader;
    fread(&optionalHeader, sizeof(optionalHeader), 1, file);

    printf("[LOADER] Entry Point: 0x%x\n", optionalHeader.AddressOfEntryPoint);
    printf("[LOADER] Image Base: 0x%lx\n", optionalHeader.ImageBase);
    printf("[LOADER] Sections: %d\n", fileHeader.NumberOfSections);

    // ===== MOVE TO SECTION HEADERS (MOST IMPORTANT FIX) =====
    fseek(file,
          dos.e_lfanew + 4 + sizeof(IMAGE_FILE_HEADER) + fileHeader.SizeOfOptionalHeader,
          SEEK_SET);

    // ===== READ SECTIONS =====
    for (int i = 0; i < fileHeader.NumberOfSections; i++) {

        IMAGE_SECTION_HEADER sec;
        fread(&sec, sizeof(sec), 1, file);

        printf("Section %d: %.8s\n", i + 1, sec.Name);

        if (sec.SizeOfRawData == 0) continue;

        // ===== MAP MEMORY =====
        void *mem = mmap(
            NULL,
            sec.SizeOfRawData,
            PROT_READ | PROT_WRITE | PROT_EXEC,
            MAP_PRIVATE | MAP_ANONYMOUS,
            -1,
            0
        );

        if (mem == MAP_FAILED) {
            perror("mmap failed");
            continue;
        }

        long curr = ftell(file);

        fseek(file, sec.PointerToRawData, SEEK_SET);
        fread(mem, sec.SizeOfRawData, 1, file);
        fseek(file, curr, SEEK_SET);

        printf("[MAP] Loaded section %.8s at %p (size: %u)\n",
               sec.Name, mem, sec.SizeOfRawData);
    }

    fclose(file);
}
