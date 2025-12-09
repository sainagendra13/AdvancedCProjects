#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_file_size(FILE *fptr_secret)
{
    fseek(fptr_secret,0,SEEK_END);
    return ftell(fptr_secret);

}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
    if(encInfo->image_capacity>(54+(2+4+4+4+encInfo->size_secret_file)*8))
    {
        return e_success;
    }
    else return e_failure;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else return e_unsupported;
}
Status read_and_validate_encode_args(char *argv[],EncodeInfo *encinfo)
{
    if(argv[2]!=NULL && strcmp(strstr(argv[2],"."),".bmp")==0)
    {
        encinfo->src_image_fname=argv[2];
    }
    else
    {
        printf("Incorrect Image file given or image file name missing!!\n");
        return e_failure;
    } 
    if(argv[3]!=NULL && strcmp(strstr(argv[3],"."),".txt")==0)
    {
        encinfo->secret_fname=argv[3];
        strcpy(encinfo->extn_secret_file,".txt");
    }
    else
    {
        printf("Incorrect Secret file given or secret file name missing!!\n");
        return e_failure;
    }
    if(argv[4]!=NULL)
    {
        encinfo->stego_image_fname=argv[4];
    }
    else
    {
        encinfo->stego_image_fname="stego.bmp";
    }
    return e_success;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];
    fseek(fptr_src_image,0,SEEK_SET);
    fread(header,sizeof(char),54,fptr_src_image);
    fwrite(header,sizeof(char),54,fptr_dest_image);
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    unsigned mask=1u<<7;
    for(int i=0;i<8;i++)
    {
        image_buffer[i]=(image_buffer[i] & 0xFE)|((data&mask)>>(7-i));
        mask=mask>>1;
    }
    return e_success;
}

Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image, EncodeInfo *encinfo)
{
    for(int i=0;i<size;i++)
    {
        //read 8 bytes of RGB data from image file
        fread(encinfo->image_data,MAX_IMAGE_BUF_SIZE,sizeof(char),fptr_src_image);
        //encode_byte_to_lsb function is called to encode the data
        encode_byte_to_lsb(data[i],encinfo->image_data);
        //After encoding the data in the same aaray, it will be written into destination image
        fwrite(encinfo->image_data,MAX_IMAGE_BUF_SIZE,sizeof(char),fptr_stego_image);
    }
    return e_success;
}


Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    //To encode every character, we call encode_data_to_imgage
    if(encode_data_to_image(magic_string,strlen(magic_string),encInfo->fptr_src_image,encInfo->fptr_stego_image,encInfo)==e_success)
    {
        return e_success;
    }
    else return e_failure;
}

Status encode_size_to_lsb(char *image_buffer, int size)
{
    unsigned int mask=1<<31;
    for(int i=0;i<32;i++)
    {
        image_buffer[i]=(image_buffer[i] & 0xFE)|((size&mask)>>(31-i));
        mask=mask>>1;
    }
    return e_success;
}

Status encode_size(int size, FILE *fptr_src_img, FILE *fptr_stego_img)
{
    char temp[32];
    fread(temp,sizeof(char),32,fptr_src_img);
    encode_size_to_lsb(temp,size);
    fwrite(temp,sizeof(char),32,fptr_stego_img);
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    encode_data_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image, encInfo->fptr_stego_image, encInfo);
    return e_success;

}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char temp[32];
    fread(temp,sizeof(char),32,encInfo->fptr_src_image);
    encode_size_to_lsb(temp,file_size);
    fwrite(temp,sizeof(char),32,encInfo->fptr_stego_image);
    return e_success;

}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while(fread(&ch,1,1,fptr_src)>0)
    {
        fwrite(&ch,1,1,fptr_dest);
    }
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    fseek(encInfo->fptr_secret,0,SEEK_SET);
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        fread(encInfo->image_data,sizeof(char),8,encInfo->fptr_src_image);
        fread(&ch,sizeof(char),1,encInfo->fptr_secret);
        encode_byte_to_lsb(ch,encInfo->image_data);
        fwrite(encInfo->image_data,sizeof(char),8,encInfo->fptr_stego_image);
    }
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image)==e_success)
    {
        return e_success;
    }
}

Status do_encoding(EncodeInfo *encInf)
{
    if(open_files(encInf)==e_success)
    {
        printf("Successfully opened all the files\n");
        if(check_capacity(encInf)==e_success)
        {
            printf("Image has enough RGB data to encode\n");
            if(copy_bmp_header(encInf->fptr_src_image,encInf->fptr_stego_image)==e_success)
            {
                printf("Copied header successfully\n");
                if(encode_magic_string(MAGIC_STRING,encInf)==e_success)
                {
                    printf("Magic String encoded successfully\n");
                    if(encode_size(strlen(".txt"),encInf->fptr_src_image,encInf->fptr_stego_image)==e_success)
                    {
                        printf("File Extension size has been encoded successfully\n");
                        if(encode_secret_file_extn(encInf->extn_secret_file,encInf)==e_success)
                        {
                            printf("File Extension has been encoded successfully\n");
                            if(encode_secret_file_size(encInf->size_secret_file,encInf)==e_success)
                            {
                                printf("Secret file size has been encoded successfully\n");
                                if(encode_secret_file_data(encInf)==e_success)
                                {
                                    printf("Encoded the secret data successully\n");
                                }
                                else
                                {
                                    printf("Failed to encode secret data\n");
                                    return e_failure;
                                }
                            }
                            else
                            {
                                printf("Failed to encode secret file size\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("Failed to encode file extension\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("Failed to encode size of file extension\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("Failed to encode magic string\n");
                    return e_failure;
                }
            }
            else
            {
                printf("Failed to copy header\n");
                return e_failure;
            }
        }
        else
        {
            printf("RGB data is insufficient to proceed encoding\n");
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