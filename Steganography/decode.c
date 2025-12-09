#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

char decode_byte_from_lsb(char *image_buffer)
{
    char ch=0;
    for(int i=0;i<8;i++)
    {
        ch=(ch<<1)|(image_buffer[i]& 1);
    }
    return ch;
}

/* Extract a 32-bit integer from 32 bytes of image data */
int decode_int_from_lsb(char *image_buffer)
{
    int value = 0;
    for (int i = 0; i < 32; i++)
    {
        value = (value << 1) | (image_buffer[i] & 1);
    }
    return value;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    //Setting the file pointer to the start of RGB data and skip header
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);
    char buffer[8];
    for(int i=0;i<strlen(MAGIC_STRING);i++)
    {
        fread(buffer,sizeof(char),8,decInfo->fptr_stego_image);
        char decoded=decode_byte_from_lsb(buffer);
        if(decoded!=magic_string[i])
        {
            return e_failure;
        }

    }
    return e_success;
}

Status open_file(DecodeInfo *decInfo)
{
    // Stego Image file open in read mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

    	return e_failure;
    }

    // Secret file
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w");
    // Do Error handling
    if (decInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->secret_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2]!=NULL && strcmp(strstr(argv[2],"."),".bmp")==0)
    {
        decInfo->stego_image_fname=argv[2];
    }
    else
    {
        printf("Incorrect Image file given or image file name missing!!\n");
        return e_failure;
    }
    if(argv[3]!=NULL)
    {
        decInfo->secret_fname=argv[3];
    }
    else
    {
        decInfo->secret_fname="decoded.txt"; // decoded.txt will be the default name
    }
    return e_success;
}
/* Decode extension size */
int decode_extension_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, sizeof(char), 32, decInfo->fptr_stego_image);
    return decode_int_from_lsb(buffer);
}

/* Decode file extension */
Status decode_secret_file_ext(DecodeInfo *decInfo, int size)
{
    char buffer[8];
    for(int i=0;i<size;i++)
    {
        fread(buffer,sizeof(char),8,decInfo->fptr_stego_image);
        decInfo->extn_secret_file[i]=decode_byte_from_lsb(buffer);
    }
    decInfo->extn_secret_file[size]='\0';
    return e_success;
}

/* Decode secret file size*/
int decode_secret_filesize(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, sizeof(char),32,decInfo->fptr_stego_image);
    return decode_int_from_lsb(buffer);
}


/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    for(int i=0;i<decInfo->size_secret_file;i++)
    {
        fread(buffer,sizeof(char),8,decInfo->fptr_stego_image);
        char decoded=decode_byte_from_lsb(buffer);
        fputc(decoded,decInfo->fptr_secret);
    }
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_file(decInfo)==e_success)
    {
        printf("Successfully opened all files\n");
        if(decode_magic_string(MAGIC_STRING,decInfo)==e_success)
        {
            printf("Magic String matched successfully\n");
            int extension_size=decode_extension_size(decInfo);
            if(extension_size==4)
            {
                printf("File extension size matched successfully: %d bytes\n",extension_size);
                if(decode_secret_file_ext(decInfo,extension_size)==e_success)
                {
                    if(strcmp(decInfo->extn_secret_file,".txt")==0)
                    {
                        printf("Secret file extension matched: %s\n",decInfo->extn_secret_file);
                        int filesize=decode_secret_filesize(decInfo);
                        printf("Extracting Secret file data: %d\n",filesize);
                        decInfo->size_secret_file=filesize;
                        if(decode_secret_file_data(decInfo)==e_success)
                        {
                            printf("File saved under %s\n",decInfo->secret_fname);
                        }
                        else
                        {
                            printf("Failed at decding the secret data\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("Incorrect or unsupported extension file\n");
                        return e_failure;
                    }
                }
            }
            else
            {
                printf("Failed to match file extension size\n");
            }
        }
        else
        {
            printf("Magic String matching failed!!!\n");
            return e_failure;
        }

    }
    else
    {
        printf("Failed to open files\n");
        return e_failure;
    }
    return e_success;
}