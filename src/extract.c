#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "tar_header.h"
#include "extract.h"

long octal_to_dec(const char *str) {
    return strtol(str, NULL, 8);
}

int extract_archive(const char *archive_path) {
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
        //1.Directory (if typefile = 5 or the name ends in '/')
        if(block.typefile == '5' || block.name[strlen(block.name)-1] == '/' ) {
            #ifdef _WIN32
                mkdir(block.name); //Windows
            #else
                mkdir(block.name, 0755); //Linux
            #endif
            printf("Created directory: %s\n", block.name);
        }
        else {
            FILE *out = fopen(block.name, "wb");
            if(!out) {
                perror("Error creating the extract file!");
                return -1;
            }
            else {
                char buff[512];
                long remaining = file_size;
                while(remaining > 0) {
                    size_t bytes_to_read = (remaining > (long)sizeof(buff)) ? sizeof(buff) : (size_t)remaining;
                    size_t read_bytes = fread(buff, 1, bytes_to_read, archive);
                    fwrite(buff, 1, read_bytes, out);
                    remaining -= read_bytes;
                }
                fclose(out);
                printf("Extracted file: %s (%ld bytes)\n", block.name, file_size);
            }
            long blocks = (file_size + 511) / 512;
            long bytes_in_blocks = blocks * 512;
            long padding_to_skip = bytes_in_blocks - file_size;
            if (padding_to_skip > 0) {
                fseek(archive, padding_to_skip, SEEK_CUR);
            }
        }
    }
    fclose(archive);
    return 0;
}