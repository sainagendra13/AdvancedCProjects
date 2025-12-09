#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    if (argc<2)
    {
        printf("Invalid Arguments passed\n");
        printf("*****************USAGE****************\n");
        printf("Encoding: ./a.out -e <beautiful.bmp> <secret.txt> [stego.bmp]\n");
        printf("Decoding: /a.out -d <stego.bmp> [decode.txt]\n");
        return 1;
    }
    if(check_operation_type(argv)==e_encode)
    {
        printf("Selected Encoding\n");
        EncodeInfo encinfo;
        if(read_and_validate_encode_args(argv,&encinfo)==e_success)
        {
            printf("Read and validate encode arguments is successful\n");
            if(do_encoding(&encinfo)==e_success)
            {
                printf("Completed Encoding\n");
                fclose(encinfo.fptr_src_image);
                fclose(encinfo.fptr_secret);
                fclose(encinfo.fptr_stego_image);
            }
            else
            {
                printf("Failed to encode\n");
            }
        }
        else
        {
            printf("Failed to read and validate encode arguments!\n");
        }
    }
    else if(check_operation_type(argv)==e_decode)
    {
        printf("Selected Decoding\n");
        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv,&decInfo)==e_success)
        {
            printf("Read and validate decode arguments is sucessful\n");
            if(do_decoding(&decInfo)==e_success)
            {
                printf("Decoding completed successully\n");
                fclose(decInfo.fptr_stego_image);
                fclose(decInfo.fptr_secret);

            }
            else
            {
                printf("Decoding failed\n");
            }
        }
        else
        {
            printf("Failed to validate decode arguments\n");
        }
    }
    else
    {
        printf("Invalid Arguments passed\n");
        printf("*****************USAGE****************\n");
        printf("Encoding: ./a.out -e <beautiful.bmp> <secret.txt> [stego.bmp]\n");
        printf("Decoding: /a.out -d <stego.bmp> [decode.txt]\n");

    }

    return 0;
}
