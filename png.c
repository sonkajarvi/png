/**
 * Copyright (c) 2026, sonkajarvi
 *
 * Licensed under the BSD 2-Clause License.
 * The full license can be found in the LICENSE.txt file.
 */

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "png.h"

/*
 * Two to the power of thirty-one. The maximum length for a chunk's data
 * section, per section 3.2. of the the PNG spec.
 * See: https://www.libpng.org/pub/png/spec/1.2/PNG-Structure.html
 */
#define LENGTH_MAX 2147483648

/*
 * This is the PNG signature, as defined in PNG spec section 3.1.
 * See: https://www.libpng.org/pub/png/spec/1.2/PNG-Structure.html
 */
static const char signature[] = {
    137, 80, 78, 71, 13, 10, 26, 10
};

/**
 * check_signature - Check that the PNG signature is correct.
 * @file: The file to check.
 */
static int read_signature(FILE *file)
{
    char buffer[8];

    /*
     * Read the first eight bytes, and make sure that they were read.
     */
    if (fread(buffer, 8, 1, file) < 1)
        goto err;

    /*
     * Compare the bytes we read to the PNG signature.
     */
    if (memcmp(signature, buffer, sizeof(*buffer)) != 0)
        goto err;

    printf("Signature: OK\n");
    return 0;

err:
    printf("Error: Invalid signature\n");
    return -1;
}

/**
 * read_ihdr - Read and print some information about IHDR chunks, as per
 * section 4.1.1. of the PNG spec.
 * See: https://www.libpng.org/pub/png/spec/1.2/PNG-Chunks.html
 *
 * @file: The file to read from.
 */
static int read_ihdr(FILE *file)
{
    uint64_t tmp64;
    uint16_t tmp16;

    if ((tmp64 = read_u32(file)) == UINT64_MAX)
        return -1;
    printf("    Width:              %u\n", (uint32_t)tmp64);

    if ((tmp64 = read_u32(file)) == UINT64_MAX)
        return -1;
    printf("    Height:             %u\n", (uint32_t)tmp64);

    if ((tmp16 = read_u8(file)) == UINT16_MAX)
        return -1;
    printf("    Bit depth:          %u\n", tmp16);

    if ((tmp16 = read_u8(file)) == UINT16_MAX)
        return -1;
    printf("    Color type:         %u\n", tmp16);

    if ((tmp16 = read_u8(file)) == UINT16_MAX)
        return -1;
    printf("    Compression method: %u\n", tmp16);

    if ((tmp16 = read_u8(file)) == UINT16_MAX)
        return -1;
    printf("    Filter method:      %u\n", tmp16);

    if ((tmp16 = read_u8(file)) == UINT16_MAX)
        return -1;
    printf("    Interlace method:   %u\n", tmp16);

    return 0;
}

/**
 * read_chunk_data - Helper function for reading and printing different chunks.
 * @file: The file to read from.
 * @type: The type of the chunk.
 * @length: The length of the data section, in bytes.
 */
static int read_chunk_data(FILE *file, const char *type, size_t length)
{
    if (strncmp("IHDR", type, 4) == 0)
        return read_ihdr(file);

    /*
     * If there is no special reader implementation, just skip the bytes.
     */
    while (length--) {
        if (fgetc(file) == EOF)
            return -1;
    }
    printf("    -\n");

    return 0;
}

static int read_chunk(FILE *file)
{
    char type[4];
    uint64_t length, crc;

    printf("Chunk:\n");

    /*
     * Read the length of the chunk. It must be between zero and 2^31.
     */
    length = read_u32(file);
    if (length == -1 || length > LENGTH_MAX)
        goto err;
    printf("  Length: %u\n", (uint32_t)length);

    /*
     * Read the type of the chunk.
     */
    if (fread(type, 4, 1, file) < 1)
        goto err;
    printf("  Type: %4s\n", type);

    /*
     * Read the chunk data, and print it to the console.
     */
    printf("  Data:\n");
    if (read_chunk_data(file, type, length))
        goto err;

    /*
     * Read the CRC of the chunk; we won't be verifying it.
     */
    crc = read_u32(file);
    if (crc == -1)
        goto err;
    printf("  CRC: %u\n", (uint32_t)crc);

    return 0;

err:
    printf("Error: Failed to read file\n");
    return -1;
}

static int read_png(FILE *file)
{
    int c;

    /*
     * Check for the PNG signature.
     */
    if (read_signature(file))
        return -1;

    do {
        if (read_chunk(file))
            return -1;

        /*
         * Check if we're at the end of the file before continuing.
         */
        if ((c = fgetc(file)) == EOF)
            break;
        ungetc(c, file);
    } while (1);

    return 0;
}

int png(const char *path)
{
    FILE *file;
    int ret;

    /*
     * Attempt to open the file.
     */
    file = fopen(path, "r");
    if (!file) {
        printf("error: file not found: %s\n", path);
        return -1;
    }

    printf("Filename: %s\n", path);
    ret = read_png(file);

    /*
     * Close the file handle.
     */
    fclose(file);

    return ret;
}
