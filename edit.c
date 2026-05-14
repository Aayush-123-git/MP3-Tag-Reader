#include <stdio.h>      // REQUIRED for FILE, fread, fseek, printf
#include "reader.h"     // Your project header
#include <string.h>
#include <stdlib.h>
#include "utils.h"
     // include your syncsafe_to_int function

void MP3_edit(FILE *fp, char *tag_edit, char *info_edit, char *file_name)// info_edit is the new information provided by user
{//tag_edit is the tag that has to be modified
    fseek(fp, 0, SEEK_SET); // move file pointer to beginning
    FILE *fp2;  // file pointer for temp file

    if ((fp2 = fopen("temp.mp3", "w")) == NULL)
    {
        fprintf(stderr, "File not created\n");
        return;
    } // open temporary mp3 file

    char buffer[10];    // buffer to copy header
    unsigned int new_size = strlen(info_edit) + 1;   // new size of edited info

    fread(buffer, 1, 10, fp);   // read first 10 bytes from mp3 file
    fwrite(buffer, 1, 10, fp2); // write first 10 bytes to temp

    while (1) // loop through frames
    {
        char tag[5]; // tag name eg. TIT2
        unsigned char s[4], s_temp[4]; // size in safesync number
        int size; // size in integer
        char flag[2]; // frame flag
        char *info = NULL; // info is the existing data w.r.t the tag eg. Shape of You

        if (fread(tag, 1, 4, fp) != 4)
            break;
        tag[4] = '\0'; // null terminate tag

        if (fread(s, 1, 4, fp) != 4)
            break;

        size = syncsafe_to_int(s); // calculate size

        if (fread(flag, 1, 2, fp) != 2)
            break;

        info = malloc(size); // Allocates size bytes of memory on the heap since size will be known only at runtime
        if (info == NULL)   //If malloc returns NULL memory allcation fails
            break;

        if (fread(info, 1, size, fp) != size) // Reads the size bytes from the file pointer and if it does not read that many bytes it frees the memory to avoid memory leak
        {
            free(info);
            break;
        }

        if (strcmp(tag, tag_edit) == 0) // check if tag matches edit tag
        {
            unsigned char encoding = 0x00;

            unsigned int frame_size = strlen(info_edit) + 1; // includes encoding byte

            fwrite(tag, 1, 4, fp2); // write tag

            s_temp[0] = (frame_size >> 21) & 0x7F; // Why & 0x7F? Because only 7 bits per byte are valid
            s_temp[1] = (frame_size >> 14) & 0x7F; // The top bit is not part of the number
            s_temp[2] = (frame_size >> 7) & 0x7F;  // If you don’t mask it out, your size becomes wrong.
            s_temp[3] = frame_size & 0x7F;

            fwrite(s_temp, 1, 4, fp2); // write new size
            fwrite(flag, 1, 2, fp2); // write flag
            fwrite(&encoding, 1, 1, fp2);
            fwrite(info_edit, 1, frame_size - 1, fp2);
        }
        else
        {
            fwrite(tag, 1, 4, fp2); // write tag
            fwrite(s, 1, 4, fp2); // write size
            fwrite(flag, 1, 2, fp2); // write flag
            fwrite(info, 1, size, fp2); // write original info
        }

        free(info); // freed exactly once
    }

    char buff[1]; // buffer for remaining data
    while (fread(buff, 1, 1, fp) > 0) // copy remaining bytes
    {
        fwrite(buff, 1, 1, fp2); // write remaining bytes
    }
    fclose(fp2);

    remove(file_name); // remove original file
    rename("temp.mp3", file_name); // rename temp file
}
