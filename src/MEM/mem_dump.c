/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "mem_dump.h"

#include <stdio.h>

#include "../include/DOS/dos_memory_constants.h"

int mem_dump_paragraph(FILE* ostream, char** mem_block, int* nchars) {
    char* p = *mem_block;
    int i;
    int n = *nchars > DOS_PARAGRAPH_SIZE ? DOS_PARAGRAPH_SIZE : *nchars;
    fprintf(ostream, " %p  ", p);
    for (i = 0; i < 16; i++)
        fprintf(ostream, i < n ? "%02X " : "   ", (unsigned char)*p++);
    fprintf(ostream, " ");
    p = *mem_block;
    for (i = 0; i < 16; i++)
        fprintf(ostream, "%c", i < n ? (*p >= 0x20 && *p <= 0x7E ? *p++ : (p++, '.')) : ' ');
    fprintf(ostream, "\n");
    *mem_block += n;
    *nchars -= n;
    return n;
}

int mem_dump_block(FILE* ostream, char* begin, char* end) {
    int nchars = end - begin;
    int nlines = 0;
    while (nchars > 0) {
        mem_dump_paragraph(ostream, &begin, &nchars);
        nlines++;
    }
    return nlines;
}
