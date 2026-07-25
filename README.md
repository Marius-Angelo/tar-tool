# tar-tool
A lightweight C implementation of a TAR archive utility following the **POSIX ustar** standard.

This project was built to understand low-level Unix system calls, file system traversal, POSIX headers, binary I/O, and block alignment at a byte level.

## Features

- **Archive Creation (`-c`)**: Creates standard TAR archives for regular files and recursively archives directories.
- **Archive Extraction (`-x`)**: Extracts files and creates nested directories directly onto the file system.
- **Archive Listing (`-t`)**: Reads and lists the contents of a TAR archive along with file sizes.
- **POSIX ustar Compliant**: Formats 512-byte blocks, computes octal mode checksums, and handles header padding according to standard specifications.

## Repository Structure

```
tar-tool/
├── include/       # Header files (.h) with structs and function prototypes
├── src/           # Implementation files (.c)
├── Makefile       # Build automation script
└── .gitignore     # Git ignore rule file
```

## Building the Project
Ensure you have a C compiler (`gcc` or `clang`) and make installed.

Clone the repository:

```Bash
git clone [https://github.com/Marius-Angelo/tar-tool.git]
cd tar-tool
```
Compile using Makefile:

```Bash
make
```
Clean build artifacts (optional):

```Bash
make clean
```

## Usage Examples
1. Create an archive (-c)
To archive multiple files or entire directories recursively:

```Bash
./out -c archive.tar file1.txt file2.txt my_directory/
```
2. List archive contents (-t)
To view all files and directories stored inside the archive without extracting them:

```Bash
./out -t archive.tar
```
3. Extract an archive (-x)
To unpack the archive contents back to the local folder:

```Bash
./out -x archive.tar
```

## How it Works
512-Byte Block Alignment: TAR files store data in fixed 512-byte blocks. Both headers and file payloads are padded with null bytes (```\0```) to match this boundary.

Directory Traversal: Uses POSIX APIs (```opendir```, ```readdir```) to recursively scan directories and handle path construction for nested structures.

Header Checksum Calculation: Calculates octal checksums for each header block to ensure archive integrity according to __ustar__ specifications.

## License
This project is open-source and available under the MIT License.
