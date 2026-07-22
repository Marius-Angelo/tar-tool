#include <stdio.h>
#include <stdlib.h>
#include "tar_header.h"

long octal_to_dec(const char *str) {
    return strtol(str, NULL, 8);
}


int main(int argc, char *argv[]) {
    FILE *archive = fopen(argv[1], "rb");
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