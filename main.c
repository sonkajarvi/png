/**
 * Copyright (c) 2026, sonkajarvi
 *
 * Licensed under the BSD 2-Clause License.
 * The full license can be found in the LICENSE.txt file.
 */

#include <stdio.h>

#include "png.h"

int main(int argc, const char **argv)
{
    const char **path;
    int ret;

    /*
     * Check that we have some input files.
     */
    if (argc <= 1) {
        printf("error: no input files\n");
        return -1;
    }

    /*
     * Loop over the input files, and print some basic PNG chunk information.
     */
    for (path = ++argv; *path; path++) {
        ret = png(*path);
        if (ret)
            return ret;
    }

    return 0;
}
