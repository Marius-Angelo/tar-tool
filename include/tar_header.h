struct header { // struct __attribute__((__packed__)) header
    char name[100]; //100
    char mode[8]; //108
    char uid[8]; //116
    char gid[8]; //124
    char size[12]; //136
    char mtime[12]; //148
    char checksum[8]; //156
    char typefile; //157
    char linkname[100]; //257
    char ustar[6]; //263
    char version[2]; //265
    char uname[32]; //297
    char gname[32]; //329
    char devmaj[8]; //337
    char devmin[8]; //345
    char pref[155]; //500
    char padding[12]; //512 
};