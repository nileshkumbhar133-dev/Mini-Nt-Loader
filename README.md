# Mini NT Loader (Wine-like Project)

## 🔥 Overview
This project is a minimal Windows compatibility layer built on Linux.

It simulates:
- NT system calls (NtCreateFile, NtReadFile, etc.)
- Virtual memory (VirtualAlloc → mmap)
- PE Loader (DOS header, NT header, Sections)

## ⚙️ Features
- PE file parsing
- Section loading into memory
- NT API simulation
- Basic loader debugging logs

## 🧠 Learning
- Windows Internals basics
- PE format structure
- Memory mapping (mmap)
- Low-level system programming

## ▶️ Run
```bash
gcc main.c ntapi/file.c utils/logger.c handle/handle_table.c memory/memory.c loader/pe_loader.c -o mini_nt
./mini_nt
