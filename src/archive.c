#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <sys/stat.h>
#include <dirent.h>

#include "tar_header.h"
#include "archive.h"

static unsigned int checksum(const struct header *block) {
    const unsigned char *bytes = (const unsigned char *)block;
    unsigned int sum = 0;
    for (size_t i = 0; i < sizeof(struct header); i++) {
        sum += bytes[i];
    }
    return sum;
}

static int fill_header(struct header *block, const char *path) {
    struct stat st;
    if (stat(path, &st) != 0) {
        perror("Stat error");
        return -1;
    }
    memset(block, 0, sizeof(struct header));
    strncpy(block->name, path, sizeof(block->name) - 1);

    snprintf(block->mode, sizeof(block->mode), "%07o", st.st_mode & 0777);

    snprintf(block->uid, sizeof(block->uid), "%07o", st.st_uid);
    snprintf(block->gid, sizeof(block->gid), "%07o", st.st_gid);
    
    snprintf(block->mtime, sizeof(block->mtime), "%011lo", (long)st.st_mtime);

    if (S_ISDIR(st.st_mode)) {
        block->typefile = '5';
        snprintf(block->size, sizeof(block->size), "%011lo", 0L);
        size_t len = strlen(block->name);
        if(len > 0 && len < sizeof(block->name) - 1 && block->name[len - 1] != '/') {
            block->name[len+1] = 0;
            block->name[len] = '/';
        } 
    } else {
        block->typefile = '0';
        snprintf(block->size, sizeof(block->size), "%011lo", (long)st.st_size);
    }
    
    strncpy(block->ustar, "ustar", 6);
    block->version[0] = '0';
    block->version[1] = '0';
    
    memset(block->checksum, ' ', sizeof(block->checksum));
    unsigned int sum = checksum(block);
    snprintf(block->checksum, sizeof(block->checksum), "%06o", sum);

    return 0;
}

static int write_file_data(FILE *archive, const char *path) {
    FILE *src = fopen(path, "rb");
    if (!src) {
        perror("Error opening source file!");
        return -1;
    }
    char buffer[512];
    size_t bytes_read = 0;
    
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        if (bytes_read < 512) {
            memset(buffer + bytes_read, 0, 512 - bytes_read);
        }
        fwrite(buffer, 512, 1, archive);
    }
    fclose(src);

    return 0;
}

static int process_path(FILE *archive, const char *path);

static int add_directory_files(FILE *archive, const char *path) {
    DIR *dir = opendir(path);
    if(!dir) {
        perror("Error opening the directory!\n");
        return -1;
    }
    struct dirent *entry;
    while((entry = readdir(dir)) != NULL) {
        if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
        
        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name); // "directory/file_name.txt"
        process_path(archive,full_path);
    }
    closedir(dir);
    return 0;
}

static int process_path(FILE *archive, const char *path) {
    struct header block;
    if(fill_header(&block,path) != 0) {
        fprintf(stderr, "Warning: Couldn't process %s\n", path);
        return -1;
    }
    fwrite(&block, sizeof(struct header), 1, archive);
    if (block.typefile == '0') {
        write_file_data(archive, path);
    } else if (block.typefile == '5') {
        add_directory_files(archive, path);
    }
    return 0;
}

int create_archive(const char *path, int file_number, char *files[]) {
    FILE *archive = fopen(path, "wb");
    if (!archive) {
        perror("Error creating the archive!");
        return -1;
    }
    for (int i = 0; i < file_number; i++) {
        process_path(archive, files[i]);
    }
    char empty_block[512] = {0};
    fwrite(empty_block, 512, 1, archive);
    fwrite(empty_block, 512, 1, archive);

    fclose(archive);
    printf("Archive %s was successfully created!\n", path);
    return 0;
}