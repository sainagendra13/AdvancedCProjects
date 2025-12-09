#include "view.h"
#include "edit.h"
#include <string.h>
#include <ctype.h>
extern char *tags[6];
extern char *tags_exp[6];
char *modifier[6] = {"-t", "-a", "-y", "-g", "-al", "-c"};

Status update_size_to_stream(int size, FILE *fptr)
{
    char buffer[4];
    buffer[0] = (size >> 24) & 0xFF;
    buffer[1] = (size >> 16) & 0xFF;
    buffer[2] = (size >> 8) & 0xFF;
    buffer[3] = size & 0xFF;

    int check = fwrite(buffer, sizeof(char), 4, fptr);
    if (check != 4)
        return failure;
    else
        return success;
}

Status write_syncsafe_size_to_stream(int size, FILE *fptr)
{
    unsigned char b[4];
    b[0] = (size >> 21) & 0x7F;
    b[1] = (size >> 14) & 0x7F;
    b[2] = (size >> 7) & 0x7F;
    b[3] = size & 0x7F;
    if (fwrite(b, 1, 4, fptr) != 4)
        return failure;
    return success;
}

Status update_tag_data(mp3reader *mpreader, FILE *fptr, long tag_end)
{
    while (ftell(mpreader->fptr_name) < tag_end)
    {
        char frame_id[5];
        if (fread(frame_id, sizeof(char), 4, mpreader->fptr_name) != 4)
            break;
        frame_id[4] = '\0';

        if (frame_id[0] == 0)
        {
            // fill remaining space with zeros
            long remaining = tag_end - ftell(fptr);
            for (long i = 0; i < remaining; i++)
                fputc(0, fptr);
            break;
        }

        fwrite(frame_id, sizeof(char), 4, fptr);

        int tag_size = get_size(mpreader->fptr_name);
        if (tag_size < 0)
            return failure;

        char flags[2];
        if (fread(flags, sizeof(char), 2, mpreader->fptr_name) != 2)
            return failure;

        if (strcmp(frame_id, mpreader->edit_tag) == 0)
        {
            // Update tag size
            int new_size = (int)strlen(mpreader->edit_value) + 1; // +1 for encoding byte
            if (update_size_to_stream(new_size, fptr) != success)
                return failure;

            // Write flags
            fwrite(flags, sizeof(char), 2, fptr);

            // Write encoding byte + new value
            char enc = 0x00;
            fwrite(&enc, sizeof(char), 1, fptr);
            fwrite(mpreader->edit_value, sizeof(char), strlen(mpreader->edit_value), fptr);
            fseek(mpreader->fptr_name, tag_size, SEEK_CUR);
        }
        else
        {
            if (update_size_to_stream(tag_size, fptr) != success)
                return failure;
            // Write flags
            fwrite(flags, sizeof(char), 2, fptr);

            // Copy original data
            char tag_buffer[tag_size];
            if (fread(tag_buffer, sizeof(char), tag_size, mpreader->fptr_name) != tag_size)
                return failure;
            fwrite(tag_buffer, sizeof(char), tag_size, fptr);
        }
    }
    return success;
}

Status validate_edit(char *argv[], mp3reader *mpreader)
{
    if (argv[2] != NULL && strcmp(strstr(argv[2], "."), ".mp3") == 0)
    {
        mpreader->fptr_name = fopen(argv[2], "rb");
        if (mpreader->fptr_name == NULL)
        {
            perror("fopen");
            fprintf(stderr, "Error: Unable to open file %s\n", argv[2]);
            return failure;
        }
    }
    if (argv[3] != NULL && argv[4] != NULL)
    {
        int found = 0;
        for (int i = 0; i < 6; i++)
        {
            if (strcmp(argv[3], modifier[i]) == 0)
            {
                found = 1;
                strncpy(mpreader->edit_tag, tags[i], sizeof(mpreader->edit_tag) - 1);
                mpreader->edit_tag[sizeof(mpreader->edit_tag) - 1] = '\0';
                if (strcmp(modifier[i], "-y") == 0)
                {
                    char check[5];
                    if (strlen(argv[4]) == 4)
                        strcpy(check, argv[4]);
                    check[4] = '\0';
                    for (int i = 0; check[i] != '\0'; i++)
                    {
                        if (!isdigit(check[i]))
                        {
                            printf("Year should be number with format(YYYY)!!!\n");
                            return failure;
                        }
                    }
                }
                mpreader->edit_value = argv[4];
                //     printf("Edit tag and value obtained %s and %s\n", mpreader->edit_tag, mpreader->edit_value);
                break;
            }
        }
        if (!found)
        {
            printf("Modifier selected not found!!!\n");
            printf("Modifier list\n");
            printf("1> Title -t\n");
            printf("2> Artist -a\n");
            printf("3> Year -y\n");
            printf("4> Genre -g\n");
            printf("5> Album -al\n");
            printf("6> Comments -c\n");
            return failure;
        }
    }
    else
    {
        printf("Invalid Arguments passed\n");
        printf("*************************USAGE**************************\n");
        printf("Edit: ./a.out -e <FILENAME> <MODIFIER> <NEW_TAG_CONTENT>\n");
        printf("Modifier list\n");
        printf("1> Title -t\n");
        printf("2> Artist -a\n");
        printf("3> Year -y\n");
        printf("4> Genre -g\n");
        printf("5> Album -al\n");
        printf("6> Comments -c\n");
        return failure;
    }
    return success;
}
int new_property_size(mp3reader *mpreader)
{
    long start = ftell(mpreader->fptr_name);
    long end = start + mpreader->size_properties;
    int new_size = mpreader->size_properties;

    while (ftell(mpreader->fptr_name) < end)
    {
        char buffer[5];
        size_t read = fread(buffer, 1, 4, mpreader->fptr_name);
        if (read != 4)
            break;

        buffer[4] = '\0';
        if (buffer[0] == 0)
            break;

        int tag_size = get_size(mpreader->fptr_name);
        fseek(mpreader->fptr_name, 2, SEEK_CUR); // skip flags

        if (strcmp(buffer, mpreader->edit_tag) == 0)
        {
            int diff = (int)strlen(mpreader->edit_value) - tag_size + 1;
            new_size += diff;
            //  printf("Matched frame %s | old_size=%d | new_len=%zu | diff=%d\n",
            //   buffer, tag_size, strlen(mpreader->edit_value) + 1, diff);
            fseek(mpreader->fptr_name, tag_size, SEEK_CUR);
            break;
        }
        else
        {
            fseek(mpreader->fptr_name, tag_size, SEEK_CUR);
        }
    }

    fseek(mpreader->fptr_name, start, SEEK_SET);
    return new_size;
}
Status edit_details(char *argv[], mp3reader *mpreader)
{
    if (validate_edit(argv, mpreader) == success)
    {
        FILE *fptr_temp = fopen("temp.mp3", "wb");
        if (fptr_temp == NULL)
        {
            perror("Temp file creation failed\n");
            return failure;
        }
        char header_buf[10];
        fread(header_buf, sizeof(char), 10, mpreader->fptr_name);
        fwrite(header_buf, sizeof(char), 10, fptr_temp); // copying header information
        mpreader->size_properties = ((header_buf[6] & 0x7F) << 21) |
                                    ((header_buf[7] & 0x7F) << 14) |
                                    ((header_buf[8] & 0x7F) << 7) |
                                    (header_buf[9] & 0x7F);
        long tag_end = mpreader->size_properties + 10;
        fseek(mpreader->fptr_name, 10, SEEK_SET);
        int property_size = new_property_size(mpreader);
        //    printf("New property size is %d and substracted value %d\n", property_size, property_size - mpreader->size_properties);
        //    printf("string lengh diff of not sunny vs sunnysunny is %d\n", (int)strlen("not sunny") - (int)strlen("sunnysunny"));
        //    printf("properties diff is %d\n", property_size - mpreader->size_properties);
        fseek(fptr_temp, 6, SEEK_SET);
        if (write_syncsafe_size_to_stream(property_size, fptr_temp) != success)
        {
            printf("Failed at updating size of properties\n");
            fclose(fptr_temp);
            fclose(mpreader->fptr_name);
            return failure;
        }

        // Reset file pointers to start of frames
        fseek(fptr_temp, 10, SEEK_SET);
        fseek(mpreader->fptr_name, 10, SEEK_SET);

        if (update_tag_data(mpreader, fptr_temp, tag_end) != success)
        {
            printf("Tag data updation failed!!!\n");
            fclose(fptr_temp);
            fclose(mpreader->fptr_name);
            return failure;
        }

        int ch;
        while ((ch = fgetc(mpreader->fptr_name)) != EOF)
            fputc(ch, fptr_temp);

        printf("File updated successfully\n");

        fclose(fptr_temp);
        fclose(mpreader->fptr_name);
        // Deleting old file and renaming new file.
        if (remove(argv[2]) != 0)
        {
            perror("Failed to delete original file");
        }
        else
        {
            if (rename("temp.mp3", argv[2]) != 0)
            {
                perror("Failed to rename temp file");
            }
        }
        mp3reader newreader;
        newreader.fptr_name = fopen(argv[2], "rb");
        if (newreader.fptr_name)
        {
            newreader.size_properties = property_size;
            fseek(newreader.fptr_name, 10, SEEK_SET);
            read_tag_and_data(&newreader);
            fclose(newreader.fptr_name);
        }
    }
    return success;
}