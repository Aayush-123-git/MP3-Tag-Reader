#include <stdio.h>      // REQUIRED for FILE, fread, fseek, printf
#include "reader.h"     // Your project header
#include<string.h>      // REQUIRED for string comparison functions

void MP3_view(FILE *fptr)          // Function to read and display MP3 title frame
{
   //1. Read Frame ID
    int count=0;                   // Counter to limit number of frames displayed
    char frame_id[5];              // Array to store frame ID
    while(count<6)                 // Loop until required frames are printed
    {
        if (fread(frame_id, 1, 4, fptr) != 4) // Read 4 bytes of frame ID
        break;                      // Break if unable to read frame ID

        frame_id[4] = '\0';         // Give last character as null character

        if (frame_id[0] == '\0')    // If very first character of frame id is '\0' break out of the loop
        break;                      // Stop reading frames

    //2. Decode Size
    // Convert sync-safe integer (ID3 format) into normal integer
     unsigned char size_bytes[4];   // Array to store size bytes
     fread(size_bytes, 1, 4, fptr); // Read 4-byte sync-safe size
     int size = syncsafe_to_int(size_bytes); // Convert to normal integer

    //3.Skip flags and text           
    fseek(fptr, 2, SEEK_CUR);       // Skip 2 bytes of frame flags

    unsigned char encoding;         // Variable to store text encoding type
    fread(&encoding, 1, 1, fptr);   // Read 1 byte (text encoding info)

    //4.Read and Print Text
    char data[size];                // Buffer to store frame text
    fread(data, 1, size - 1, fptr); // Read text data excluding encoding byte
    data[size - 1] = '\0';          // Null-terminate string

    if (!strcmp(frame_id,"TIT2") || !strcmp(frame_id,"TPE1") ||
        !strcmp(frame_id,"TALB") || !strcmp(frame_id,"TYER") ||
        !strcmp(frame_id,"TCON"))
        {                            // Check if frame ID matches normal text frames

            printf("%s : ", frame_id); // Print frame ID

            int i = 0;                 // Start index for normal frames

            if (encoding == 0x01)      // Check if encoding is UTF-16
            {
                for (int j = i + 2; j < size - 1; j += 2) // Print only lower byte (ASCII)
                    if (data[j] >= 32 && data[j] <= 126)
                        putchar(data[j]);     // Print printable ASCII
            }
            else
            {
                printf("%s", &data[i]);       // Print ASCII / UTF-8 text
            }

            printf("\n");                     // Print newline
            count++;                          // Increment displayed frame count
        }
    else if (!strcmp(frame_id,"COMM"))       // Check if frame is comment frame
        {
            printf("%s : ", frame_id);       // Print frame ID

            int i = 3;                       // Skip language (3 bytes)
            while (data[i] != '\0') i++;     // Skip short description
            i++;                             // Move to actual comment text

            if (encoding == 0x01)            // UTF-16
            {
                for (int j = i + 2; j < size - 1; j += 2) // Print ASCII only
                    if (data[j] >= 32 && data[j] <= 126)
                        putchar(data[j]);                 // Print printable ASCII
            }
            else
            {
                printf("%s", &data[i]);       // Print ASCII / UTF-8 comment
            }

            printf("\n");                     // Print newline
            count++;                          // Increment displayed frame count
        }
    }        
}
