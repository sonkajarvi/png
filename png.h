/**
 * Copyright (c) 2026, sonkajarvi
 *
 * Licensed under the BSD 2-Clause License.
 * The full license can be found in the LICENSE.txt file.
 */

#ifndef __PNG_H__
#define __PNG_H__

#include <stdint.h>
#include <stdio.h>

/**
 * read_u8 - Read an unsigned byte from a file.
 * @file: The file to read from.
 *
 * Returns UINT16_MAX on error.
 */
static inline uint16_t read_u8(FILE *file)
{
    return (uint16_t)fgetc(file);
}

/**
 * read_u32 - Read a 32-bit unsigned value from a file.
 * @file: The file to read from.
 *
 * Returns UINT64_MAX on error.
 */
static inline uint64_t read_u32(FILE *file)
{
    uint8_t buffer[4];
    uint64_t ret;

    if (fread(buffer, 4, 1, file) < 1)
        return UINT64_MAX;

    return (buffer[0] << 24) | (buffer[1] << 16) | (buffer[2] << 8) | buffer[3];
}

/**
 * png - Print some basic chunk information of a PNG file.
 * @path: Path of the file.
 */
int png(const char *path);

#endif /* !__PNG_H__ */
