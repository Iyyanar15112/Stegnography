#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"
#include "types.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2], ".bmp") != NULL)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    if(argv[3] == NULL)
    {
        strcpy(decInfo->output_fname, "decoded");
    }
    else
    {
        strcpy(decInfo->output_fname, argv[3]);
    }

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if(decInfo->fptr_stego_image == NULL)
    {
        printf("Unable to open stego image\n");
        return e_failure;
    }

    return e_success;
}

Status skip_bmp_header(FILE *fptr)
{
    fseek(fptr, 54, SEEK_SET);
    return e_success;
}

Status decode_byte_from_lsb(char *data, FILE *fptr)
{
    char buffer[8];

    *data = 0;

    fread(buffer, 8, 1, fptr);

    for(int i = 0; i < 8; i++)
    {
        *data = (*data << 1) | (buffer[i] & 1);
    }

    return e_success;
}

Status decode_size_from_lsb(int *size, FILE *fptr)
{
    char buffer[32];

    *size = 0;

    fread(buffer, 32, 1, fptr);

    for(int i = 0; i < 32; i++)
    {
        *size = (*size << 1) | (buffer[i] & 1);
    }

    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[10];

    for(int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        decode_byte_from_lsb(&magic[i], decInfo->fptr_stego_image);
    }

    magic[strlen(MAGIC_STRING)] = '\0';

    if(strcmp(magic, MAGIC_STRING) == 0)
    {
        printf("Magic string matched\n");
        return e_success;
    }
    else
    {
        printf("Magic string not matched\n");
        return e_failure;
    }
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    decode_size_from_lsb(&decInfo->extn_size, decInfo->fptr_stego_image);
    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    for(int i = 0; i < decInfo->extn_size; i++)
    {
        decode_byte_from_lsb(&decInfo->extn_secret_file[i],
                             decInfo->fptr_stego_image);
    }

    decInfo->extn_secret_file[decInfo->extn_size] = '\0';

    strcat(decInfo->output_fname, decInfo->extn_secret_file);

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if(decInfo->fptr_output == NULL)
    {
        printf("Unable to create decoded output file\n");
        return e_failure;
    }

    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    int size;

    decode_size_from_lsb(&size, decInfo->fptr_stego_image);

    decInfo->size_secret_file = size;

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;

    for(int i = 0; i < decInfo->size_secret_file; i++)
    {
        decode_byte_from_lsb(&ch, decInfo->fptr_stego_image);
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }

    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo) == e_success)
        printf("Decode file opened successfully\n");
    else
        return e_failure;

    skip_bmp_header(decInfo->fptr_stego_image);

    if(decode_magic_string(decInfo) == e_success)
        printf("Magic string decoded successfully\n");
    else
        return e_failure;

    decode_secret_file_extn_size(decInfo);

    decode_secret_file_extn(decInfo);

    decode_secret_file_size(decInfo);

    decode_secret_file_data(decInfo);

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    return e_success;
}