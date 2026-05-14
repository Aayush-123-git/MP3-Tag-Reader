#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "reader.h"

int main()
{
    while (1) // Loop to start program again
    {
        FILE *fp;       // File pointer for MP3 file
        char buffer[4]; // Buffer to store "ID3"
        char str[50];

        printf("Enter the file you want to open: ");
        scanf("%s", str);

        fp = fopen(str, "rb"); // Open MP3 file in binary mode

        if (fp == NULL) // Check if file opened
        {
            printf("File not Found\n");
            continue; // restart loop
        }

        fread(buffer, 1, 3, fp); // Read first 3 bytes
        buffer[3] = '\0';        // Null terminate string

        if (strcmp(buffer, "ID3") != 0) // Check ID3 header
        {
            printf("It is not an MP3 file\n");
            fclose(fp);
            continue; // restart loop
        }

        printf("Valid MP3 file detected\n");

        fseek(fp, 10, SEEK_SET); // Skip 10-byte ID3 header
        char ch;
        printf("Enter the operation -> \n Press -v for View\t2.Press -e for Edit\tPress -c for Exit ----------: ");
        scanf(" -%c", &ch);

        char tag_edit[5];
        char info_edit[200];
        char file_name[50];
        strcpy(file_name, str);

        switch (ch)
        {
        case 'v':
            MP3_view(fp); // Call mp3 view fn.
            break;

        case 'e':
        {
            char flag;
            char tag_edit[5];
            printf("Enter the field to edit:\n");
            printf(" -t = Title\n -a = Artist\n -y = Year\n -g = Genre\n -A = Album\n -c = Comment\n");
            printf("Choice: ");
            scanf(" -%c", &flag);

            // Map flag to actual ID3v2 tag
            switch (flag)
            {
            case 't':
                strcpy(tag_edit, "TIT2");
                break;
            case 'a':
                strcpy(tag_edit, "TPE1");
                break;
            case 'y':
                strcpy(tag_edit, "TYER");
                break;
            case 'g':
                strcpy(tag_edit, "TCON");
                break;
            case 'A':
                strcpy(tag_edit, "TALB");
                break;
            case 'c':
                strcpy(tag_edit, "COMM");
                break;
            default:
                printf("Invalid choice!\n");
                continue; // go back to start of main loop
            }

            printf("Enter the new information: ");
            scanf(" %199[^\n]", info_edit);

            MP3_edit(fp, tag_edit, info_edit, file_name);

            printf("Contact updated successfully!\n"); // Success message
        }
        break;

        case 'c':
            MP3_exit(fp);
            return 0; // Exit program

        default:
            printf("Enter valid input\n");
            break;
        }

        fclose(fp);   // Close original file before starting over
        printf("\n"); // nice spacing before restarting
    }

    return 0; // End program (never reached)
}
