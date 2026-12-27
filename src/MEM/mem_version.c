/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "mem_version.h"
#include "../include/DOS/dos_version.h"

#if DOS_VERSION_FULL < MEM_MIN_DOS_VERSION
#pragma message("found DOSLIB " DOS_VERSION_STRING)
#error vendored DOSLIB headers incorrect version
#endif

unsigned int mem_version() {
    return MEM_VERSION;
}

const char* mem_version_string() {
    return MEM_VERSION_STRING;
}
