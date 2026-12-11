#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"

int main(int argc, char *argv[])
{
    OperationType operation;
    EncodeInfo encInfo;
    DecodeInfo dncInfo;

    if (argc < 3 || argc > 5)
    {
        printf("ERROR: Unsupported Operation\nEncoding: ./a.out -e <.bmp_file> <.text_file> [output file]\nDecoding: ./a.out -d <.bmp_file> [output file]\n");
        return 1;
    }

    operation = check_operation_type(argv);

    if (operation == e_encode)
    {
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            if (do_encoding(&encInfo) == e_success)
            {
                printf("INFO: ## Encoding completed successfully ##\n");
            }
            else
            {
                printf("Error: Encoding failed!\n");
            }
        }
        else
        {
            printf("ERROR: Unsupported Operation\nEncoding: ./a.out -e <.bmp_file> <.text_file> [output file]\nDecoding: ./a.out -d <.bmp_file> [output file]\n");
            return -1;
        }
    }
    else if (operation == e_decode)
    {
        if (read_and_validate_dncode_args(argv, &dncInfo) == e_success)
        {
            if (do_decoding(&dncInfo) == e_success)
            {
                printf("INFO: ## Decoding completed successfully ##\n");
            }
            else
            {
                printf("Error: Decoding failed!\n");
            }
        }
    }
    else
    {
        printf("ERROR: Unsupported Oeration\nEncoding: ./a.out -e <.bmp_file> <.text_file> [output file]\nDecoding: ./a.out -d <.bmp_file> [output file]\n");
        return -1;
    }

    return 0;
}