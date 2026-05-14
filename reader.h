#ifndef READER_H
#define READER_H

#include <stdio.h>

int syncsafe_to_int(unsigned char size[4]);  // prototype
void MP3_view(FILE *fptr);                    // prototype
void MP3_edit(FILE *fp, char *tag_edit, char *info_edit, char *file_name);
void MP3_exit(FILE *fptr);

#endif

