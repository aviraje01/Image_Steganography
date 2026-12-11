#include <stdio.h>
#include <string.h>
#include "common.h"
#include "encode.h"
#include "types.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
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
    printf("INFO: Open required files\n");
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }
    else
    {
        printf("INFO: Open beautiful.bmp\n");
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
    else
    {
        printf("INFO: Open secret.txt\n");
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
    else
    {
        printf("INFO: Open stego_img.bmp\n");
    }

    // No failure return e_success
    return e_success;
}

OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (strstr(argv[2], ".bmp") == NULL)
    {
        printf("Error: Source image must be .bmp file\n");
        return e_failure;
    }

    encInfo->src_image_fname = argv[2];

    if (argv[3] == NULL)
    {
        printf("Error: Secret file not provided\n");
        return e_failure;
    }

    encInfo->secret_fname = argv[3];

    if (argv[4] != NULL)
    {
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        printf("INFO: Output file not mentioned. Creating stego_img.bmp as default\n");
        encInfo->stego_image_fname = "stego_img.bmp";
    }

    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_failure)
    {
        return e_failure;
    }

    printf("INFO: ## Encoding Procedure Started ##\n");
    if (check_capacity(encInfo) == e_failure)
    {
        printf("Error: beautiful.bmp doesn't have the capacity to handle secret.txt\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Copying Image header\n");
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error: Cannot Copying Image header\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Encoding Magic String Signature\n");
    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("Error: Cannot Encoding Magic String Signature\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Encoding secret.txt File Extension\n");
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("Error: Cannot Encoding secret.txt File Extension\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Encoding Extension Size\n");
    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        printf("Error: Cannot Encode Extension Size\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Encoding secret.txt File Size\n");
    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Error: Cannot Encoding secret.txt File Size\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Encoding secret.txt File Data\n");
    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Error: Cannot Encoding secret.txt File Data\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    printf("INFO: Copying left Over Data\n");
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error: Cannot Copying left Over Data\n");
        return e_failure;
    }
    else
    {
        printf("INFO: DONE\n");
    }

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    printf("INFO: Checking for secret.txt size\n");
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    printf("INFO: Checking for beautiful.bmp capacity to handle secret.txt\n");
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    uint required_size =
        (strlen(MAGIC_STRING) +
         MAX_FILE_SUFFIX +
         sizeof(int) +
         encInfo->size_secret_file) *
        8;

    if (encInfo->image_capacity >= required_size)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);

    uint size = ftell(fptr);

    rewind(fptr);

    return size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];

    rewind(fptr_src_image);

    if (fread(header, 1, 54, fptr_src_image) != 54)
    {
        return e_failure;
    }

    if (fwrite(header, 1, 54, fptr_dest_image) != 54)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if (encode_data_to_image((char *)magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];

    for (int i = 0; i < size; i++)
    {
        if (fread(image_buffer, 1, 8, fptr_src_image) != 8)
        {
            return e_failure;
        }

        if (encode_byte_to_lsb(data[i], image_buffer) == e_failure)
        {
            return e_failure;
        }

        if (fwrite(image_buffer, 1, 8, fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> (7 - i)) & 1);
    }

    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if (encode_data_to_image((char *)file_extn, strlen(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char size_data = size;

    if (encode_data_to_image(&size_data, 1, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char size_data[4];

    for (int i = 0; i < 4; i++)
    {
        size_data[i] = (file_size >> (24 - i * 8)) & 0xFF;
    }

    if (encode_data_to_image(size_data, 4, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    for (int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(encInfo->secret_data, 1, 1, encInfo->fptr_secret);

        if (encode_data_to_image(encInfo->secret_data, 1, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer[1024];
    size_t bytes;

    while ((bytes = fread(buffer, 1, sizeof(buffer), fptr_src)) > 0)
    {
        if (fwrite(buffer, 1, bytes, fptr_dest) != bytes)
        {
            return e_failure;
        }
    }

    if (ferror(fptr_src))
    {
        return e_failure;
    }

    return e_success;
}