#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    // Step 1: Check if argc >= 4
    if (argc >= 4)
    {
        if (check_operation_type(argv[1]) == e_encode)
        {
            EncodeInfo enc_info;

            if (read_and_validate_encode_args(argv, &enc_info) == e_success)
            {
                printf("Read and Validate Success\n");
            }
            else
            {
                printf("Read and Validate Failure\n");
                return 0;
            }

            if (do_encoding(&enc_info) != e_success)
            {
                printf("Encoding Failed\n");
                return 0;
            }
            else
            {
                printf("Encoding Success\n");
            }
        }
        else if (check_operation_type(argv[1]) == e_decode)
        {
            DecodeInfo dec_info;

            if (read_and_validate_decode_args(argv, &dec_info) == e_success)
            {
                printf("Read and Validate Success\n");
            }
            else
            {
                printf("Read and Validate Failure\n");
                return 0;
            }

            if (do_decoding(&dec_info) != e_success)
            {
                printf("Decoding Failed\n");
                return 0;
            }
            else
            {
                printf("Decoding Success\n");
            }
        }
        else
        {
            printf("Unsupported operation type.\n");
        }
    }
    else
    {
        printf("Insufficient arguments provided.\n");       
    }   
    return 0;
}

// Function to check operation type
OperationType check_operation_type(char *symbol)
{
    if (strcmp(symbol, "-e") == 0)
    {
        printf("Encoding Mode\n");
        return e_encode;
    }
    else if (strcmp(symbol, "-d") == 0)
    {
        printf("Decoding Mode\n");
        return e_decode;
    }
    else
    {
        printf("Unsupported Mode\n");
        return e_unsupported;
    }
}
