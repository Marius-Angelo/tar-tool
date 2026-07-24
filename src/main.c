#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tar_header.h"
#include "extract.h"
#include "archive.h"


int list_archive(const char *archive_path) {
    FILE *archive = fopen(archive_path, "rb");
    if(!archive ) {
        perror("Error opening archive!");
        return -1;
    }
    struct header block;
    while(fread(&block, sizeof(struct header), 1, archive) == 1) {
        if(block.name[0] == 0) {
            //empty block
            break;
        }
        long file_size = octal_to_dec(block.size);
        long blocks = (file_size + 511) / 512;
        long bytes_to_skip = blocks * 512;

        printf("%-30s %-10ld\n", block.name, file_size);
        fseek(archive, bytes_to_skip, SEEK_CUR);
    }
    fclose(archive);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <option> <archive.tar> [files...]\n", argv[0]);
        fprintf(stderr, "Options:\n");
        fprintf(stderr, "  -t    List contents of the archive\n");
        fprintf(stderr, "  -x    Extract files from the archive\n");
        fprintf(stderr, "  -c    Create a new archive\n");
        return -1;
    }
    if(strcmp(argv[1], "-t") == 0) {
        list_archive(argv[2]);
    }
    else
        if(strcmp(argv[1], "-x") == 0) {
            return extract_archive(argv[2]);
        }
        else
            if(strcmp(argv[1], "-c") == 0) {
                if(argc < 4) {
                    fprintf(stderr, "Error: Must specify at least one file or directory to archive!\n");
                    return -1;
                }
                return create_archive(argv[2], argc-3, &argv[3]);
            }
            else {
                fprintf(stderr, "Unknown option: %s\n", argv[1]);
                return -1;
            }

    return 0;
}