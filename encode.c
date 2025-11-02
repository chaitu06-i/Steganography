#include <stdio.h>
#include<string.h>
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

uint get_file_size(FILE *fptr)
{
    // Find the size of secret file data
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

/*

 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(argv[2][0] != '.')
    {
        if(strstr(argv[2],".bmp") != NULL)
        {
            encInfo->src_image_fname = argv[2];
        }
        else
        {
            printf("ERROR : source image should be .bmp file\n");
            return e_failure;
        }
    }

    //check whether the file name is there or not(before .)
    //check the src file is having (.bmp) or not.
    //encinfo ->src_image_fname = argv[2];

    if(argv[3][0] != '.')
    {
        if(strstr(argv[3],".txt") != NULL||strstr(argv[3],".c") != NULL||strstr(argv[3],".h") != NULL||strstr(argv[3],".sh") != NULL)
        {
            encInfo ->secret_fname = argv[3];
            strcpy(encInfo->extn_secret_file, "txt");
        }
        else
        {
            printf("ERROR :secret file should be .txt/.c/.h/.sh file\n");
            return e_failure;
        }
    }
    if(argv[4]==NULL)
    {
        encInfo->stego_image_fname="default.bmp";
    }
    else
    {
        encInfo->stego_image_fname=argv[4];
    }
    return e_success;


    //check the whether the file name is there or not (before.)
    //check the src file is having(.txt ot .t ot .h or .sh) or not
    //encInfo ->src_image_frame = argv[3];

    //check whether the argv[4] is having NULL or not
    //encInfo -> stego_image_frame = "default . bmp";
    //check the whether the file name is there or not (before.)
    //check the src file is having(.bmp) or not
    //encInfo ->stego_image_frame = argv[4];

    //return failure
}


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

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo ->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo ->size_secret_file = get_file_size(encInfo->fptr_secret);
    char *extn = strstr(encInfo->secret_fname, ".txt");
    int extn_size = strlen(extn); 
    int total_bytes = 54 + (strlen(MAGIC_STRING) + 8) + 32 + (extn_size *8) + 32 + (encInfo->size_secret_file * 8);
    if (encInfo->image_capacity > total_bytes)
    {
        printf("Sufficient Capacity\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }

}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    rewind(fptr_src_image);
    fread(buffer,54,1,fptr_src_image);
    fwrite(buffer,54,1,fptr_dest_image);
    if(ftell(fptr_src_image) == ftell(fptr_dest_image))
    {
        printf("BMP Header Copied\n");
        return e_success;
    }
    else
      return e_failure;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char image_buffer[8];
    for(size_t i=0; i<strlen(magic_string); i++)
    {
        fread(image_buffer,8,1,encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i],image_buffer);
        fwrite(image_buffer,8,1,encInfo->fptr_stego_image);
    }
    return e_success;

}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(size,image_buffer);
    fwrite(image_buffer,32,1,encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char image_buffer[8];
    for(size_t i=0; i<strlen(file_extn); i++)
    {
        fread(image_buffer,8,1,encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i],image_buffer);
        fwrite(image_buffer,8,1,encInfo->fptr_stego_image);
    }
    return e_success;

}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb((int) file_size,image_buffer);
    fwrite(image_buffer,32,1,encInfo->fptr_stego_image);
    return e_success;

}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);
    fread(encInfo->secret_data,encInfo->size_secret_file,1,encInfo->fptr_secret);
    char image_buffer[8];
    for(size_t i=0; i<encInfo->size_secret_file; i++)
    {
        fread(image_buffer,8,1,encInfo->fptr_src_image);
        encode_byte_to_lsb(encInfo->secret_data[i],image_buffer);
        fwrite(image_buffer,8,1,encInfo->fptr_stego_image);
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while(fread(&ch,1,1,fptr_src))
    {
        fwrite(&ch,1,1,fptr_dest);
    }
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(size_t i=0;i<8;i++)
    {
        image_buffer[i] = image_buffer[i] & (~1) | ((data >> i) & 1);
    }
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    for(size_t i=0;i<32;i++)
    {
        imageBuffer[i] = imageBuffer[i] & (~1) | ((size >> i) & 1);
    }
}

Status do_encoding(EncodeInfo *encInfo)
{
 if(open_files(encInfo) != e_success) return e_failure;
    if(check_capacity(encInfo) != e_success) return e_failure;
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)!=e_success) return e_failure;
    if(encode_magic_string(MAGIC_STRING, encInfo)!=e_success) return e_failure;
    if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo)!=e_success) return e_failure;
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success) return e_failure;
    if(encode_secret_file_size(encInfo->size_secret_file,encInfo)!=e_success) return e_failure;
    if (encode_secret_file_data(encInfo) != e_success) return e_failure;
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success) return e_failure;
    printf("✅ Encoding completed successfully...\n");
    return e_success;
}
