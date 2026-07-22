#include <stdio.h>
#include "tar_header.h"
int main(int argc, char *argv[]) {
    printf("%ld", sizeof(struct header));
    return 0;
}