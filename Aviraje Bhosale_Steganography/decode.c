#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"
#include "types.h"

Status read_and_validate_dncode_args(char *argv[], DecodeInfo *dncInfo)
{
    if (strstr(argv[2], ".bmp") == NULL)
    {
        printf("Error: Source image must be .bmp file\n");
        return e_failure;
    }

    dncInfo->stego_image_fname = argv[2];

    if (argv[3] != NULL)
    {
        dncInfo->output_fname = argv[3];
    }
    else
    {
        printf("INFO: Output file not mentioned. creating output.txt as default\n");
        dncInfo->output_fname = "output.txt";
    }

    return e_success;
}

Status open_file(DecodeInfo *dncInfo)
{
    // Stego Image file
    dncInfo->fptr_stego_image = fopen(dncInfo->stego_image_fname, "r");
    // Do Error handling
    if (dncInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", dncInfo->stego_image_fname);

        return e_failure;
    }
    else
    {
        printf("INFO: Open stego_img.bmp\n");
    }

    // Output file
    dncInfo->fptr_output = fopen(dncInfo->output_fname, "w");
    // Do Error handling
    if (dncInfo->fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", dncInfo->output_fname);

        return e_failure;
    }
    else
    {
        printf("INFO: Open %s\n", dncInfo->output_fname);
    }

    // No failure return e_success
    return e_success;
}

Status do_decoding(DecodeInfo *dncInfo)
{
    if (open_file(dncInfo) == e_failure)
    {
        return e_failure;
    }

    fseek(dncInfo->fptr_stego_image, 54, SEEK_SET);

    printf("INFO: ## Decoding Procedure Started ##\n");
    printf("INFO: Decoding Magic String Signature\n");
    if (decode_magic_string(MAGIC_STRING, dncInfo) == e_failure)
    {
        printf("Error: Cannot Decoding Magic String Signature\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    int extn_size;

    printf("INFO: Decoding Extension Size\n");
    if (decode_output_file_extn_size(&extn_size, dncInfo) == e_failure)
    {
        printf("Error: Cannot Decode Extension Size\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Decoding Output.txt File Extension\n");
    if (decode_output_file_extn(dncInfo->extn_output_file, dncInfo) == e_failure)
    {
        printf("Error: Cannot Decoding output.txt File Extension\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Decoding output.txt File Size\n");
    if (decode_output_file_size(dncInfo) == e_failure)
    {
        printf("Error: Cannot Decoding output.txt File Size\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Decoding output.txt File Data\n");
    if (decode_output_file_data(dncInfo) == e_failure)
    {
        printf("Error: Cannot Decoding output.txt File Data\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    return e_success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *dncInfo)
{
    char buffer[8];
    char decoded_data[3];

    for (int i = 0; i < 2; i++)
    {
        if (fread(buffer, 1, 8, dncInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }

        decode_byte_from_lsb(buffer, &decoded_data[i]);
    }

    decoded_data[2] = '\0';

    if (strcmp(decoded_data, magic_string) == 0)
    {
        return e_success;
    }

    return e_failure;
}

Status decode_output_file_extn(const char *file_extn, DecodeInfo *dncInfo)
{
    char buffer[8];

    int len = strlen(file_extn);

    for (int i = 0; i < len; i++)
    {
        fread(buffer, 8, 1, dncInfo->fptr_stego_image);

        decode_byte_from_lsb(buffer, &dncInfo->extn_output_file[i]);
    }

    dncInfo->extn_output_file[len] = '\0';

    return e_success;
}

Status decode_output_file_extn_size(int *size, DecodeInfo *dncInfo)
{
    char buffer[8];
    char data;

    if (fread(buffer, 1, 8, dncInfo->fptr_stego_image) != 8)
    {
        return e_failure;
    }

    decode_byte_from_lsb(buffer, &data);

    *size = (unsigned char)data;

    return e_success;
}

Status decode_output_file_size(DecodeInfo *dncInfo)
{
    char buffer[8];
    char data;
    long size = 0;

    for (int i = 0; i < 4; i++)
    {
        if (fread(buffer, 1, 8, dncInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }

        decode_byte_from_lsb(buffer, &data);

        size = (size << 8) | (unsigned char)data;
    }

    dncInfo->size_output_file = size;

    return e_success;
}

Status decode_output_file_data(DecodeInfo *dncInfo)
{
    char image_buffer[MAX_OUTPUT_IMAGE_BUF_SIZE];
    char data;

    for (long i = 0; i < dncInfo->size_output_file; i++)
    {
        if (fread(image_buffer, 8, 1, dncInfo->fptr_stego_image) != 1)
        {
            return e_failure;
        }

        decode_byte_from_lsb(image_buffer, &data);

        fwrite(&data, 1, 1, dncInfo->fptr_output);
    }

    return e_success;
}

Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    char ch = 0;

    for (int i = 0; i < 8; i++)
    {
        ch = ch << 1;

        ch = ch | (image_buffer[i] & 1);
    }

    *data = ch;

    return e_success;
}