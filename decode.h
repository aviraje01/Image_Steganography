#ifndef DECODE_H
#define DECODE_H

#include "types.h"

#define MAX_OUTPUT_BUF_SIZE 1
#define MAX_OUTPUT_IMAGE_BUF_SIZE (MAX_OUTPUT_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* output File Info */
    char *output_fname;
    FILE *fptr_output;
    char extn_output_file[MAX_FILE_SUFFIX];
    char output_data[MAX_OUTPUT_BUF_SIZE];
    long size_output_file;

    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

} DecodeInfo;

Status read_and_validate_dncode_args(char *argv[], DecodeInfo *dncInfo);
Status open_file(DecodeInfo *dncInfo);
Status do_decoding(DecodeInfo *dncInfo);
Status decode_magic_string(const char *magic_string, DecodeInfo *dncInfo);
Status decode_output_file_extn(const char *file_extn, DecodeInfo *dncInfo);
Status decode_output_file_extn_size(int *size, DecodeInfo *dncInfo);
Status decode_output_file_size(DecodeInfo *dncInfo);
Status decode_output_file_data(DecodeInfo *dncInfo);
Status decode_byte_from_lsb(char *image_buffer, char *data);

#endif