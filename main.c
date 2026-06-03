/*
     NAME        : S.IYYANAR
     DATE        : 25/05/2026
     DESCRIBTION : PROGRAM FOR STEGANOGRAPHY 

*/#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    if(argc < 4)
    {
        printf("Usage: ./a.out -e source.bmp secret.txt [output.bmp]\n");
        return e_failure;
    }

    OperationType op = check_operation_type(argv[1]);

    if(op == e_encode)
    {
        EncodeInfo encInfo;

        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("Read and validation success\n");

            if(do_encoding(&encInfo) == e_success)
            {
                printf("Encoding completed successfully\n");
            }
            else
            {
                printf("Encoding failed\n");
                return e_failure;
            }
        }
        else
        {
            printf("Read and validation failed\n");
            return e_failure;
        }
    }
    else if(op == e_decode)
{
    DecodeInfo decInfo;

    if(read_and_validate_decode_args(argv, &decInfo) == e_success)
    {
        printf("Decode validation success\n");

        if(do_decoding(&decInfo) == e_success)
        {
            printf("Decoding completed successfully\n");
        }
        else
        {
            printf("Decoding failed\n");
            return e_failure;
        }
    }
    else
    {
        printf("Decode validation failed\n");
        return e_failure;
    }
}
    else
    {
        printf("Unsupported operation\n");
        return e_failure;
    }

    return e_success;
}

OperationType check_operation_type(char *symbol)
{
    if(strcmp(symbol, "-e") == 0)
        return e_encode;
    else if(strcmp(symbol, "-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}