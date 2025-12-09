#include "view.h"
#include <string.h>

char *tags[6] = {"TIT2", "TPE1", "TYER", "TCON", "TALB", "COMM"};
char *tags_exp[6] = {"Title", "Artist", "Year", "Genre", "Album", "Comments"};

Operation check_operation(char *argv[])
{
    if (strcmp(argv[1], "-v") == 0)
    {
        return view;
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        return edit;
    }
    else
        return unsupported;
}
int get_size(FILE *fptr)
{
    int value = 0;
    unsigned char buffer[4];
    fread(buffer, sizeof(char), 4, fptr);
    value = (buffer[0] << 24) | (buffer[1] << 16) | (buffer[2] << 8) | buffer[3];
    return value;
}

Status read_tag_and_data(mp3reader *mpreader)
{
    while (ftell(mpreader->fptr_name) <= (long)(mpreader->size_properties + 10))
    {
        char buffer[5];
        fread(buffer, sizeof(char), 4, mpreader->fptr_name);
        buffer[4] = '\0';
        if (buffer[0] == 0)
            break;
        int found = 0;
        int tag_size = get_size(mpreader->fptr_name);
        //   printf("Tag size check: %d\n",tag_size);
        fseek(mpreader->fptr_name, 2, SEEK_CUR);
        for (int i = 0; i < 6; i++)
        {

            if (strcmp(buffer, tags[i]) == 0)
            {
                found = 1;
                printf("%s : ", tags_exp[i]);
                char tag_buffer[tag_size + 1];
                int buffer_read = fread(tag_buffer, sizeof(char), tag_size, mpreader->fptr_name);
                tag_buffer[buffer_read] = '\0';
                unsigned char ch = tag_buffer[0];
                if (strcmp(buffer, "COMM") == 0)
                {
                    for(int i=0;i<tag_size;i++)
                    {
                        printf("%c",tag_buffer[i]);
                    }
                    printf("\n");
                    break;
                }
                else
                {
                    if (ch == 0x00 || ch == 0x01 || ch == 0x03)
                        printf("%s\n", tag_buffer + 1);
                    else
                        printf("%s\n", tag_buffer);
                    break;
                }
            }
        }
        if (found == 0)
        {
            fseek(mpreader->fptr_name, tag_size, SEEK_CUR);
        }
    }
    return success;
}

void viewdetails(char *argv[], mp3reader *mpreader)
{
    if (argv[2] != NULL && strcmp(strstr(argv[2], "."), ".mp3") == 0)
    {
        mpreader->fptr_name = fopen(argv[2], "rb");
        if (mpreader->fptr_name == NULL)
        {
            perror("fopen");
            fprintf(stderr, "Error: Unable to open file %s\n", argv[2]);
        }
    }
    char id[3];
    fread(id, sizeof(char), 3, mpreader->fptr_name);
    printf("ID received in data: %s\n", id);
    if (strcmp(id, "ID3") == 0)
    {
        printf("ID and version matched\n");
    }
    else
    {
        printf("ID and version is unsupported\n");
    }
    fseek(mpreader->fptr_name, 6, SEEK_SET);
    mpreader->size_properties = get_size(mpreader->fptr_name);
    //  printf("Size of Properties %d\n", mpreader->size_properties);
    if (read_tag_and_data(mpreader) == failure)
    {
        printf("Error in the file data\n");
    }
    fclose(mpreader->fptr_name);
}