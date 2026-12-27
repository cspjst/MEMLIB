/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef MEM_VERSION_H
#define MEM_VERSION_H

#define MEM_VERSION_MAJOR  0
#define MEM_VERSION_MINOR  6
#define MEM_VERSION_PATCH  3

/**
 * single comparable value: 0xMMmm (major high byte, minor low byte)
 * matches the way DOS reports its own version (major in AH, minor in AL)
 */
#define MEM_VERSION        ((MEM_VERSION_MAJOR << 8) | MEM_VERSION_MINOR)

/**
 * full comparable value: 0xMMmmpp (major, minor and patch a byte each), a long
 * for the minimum-version checks, which must be able to name a patch
 */
#define MEM_VERSION_FULL   ((MEM_VERSION_MAJOR * 65536L) | (MEM_VERSION_MINOR << 8) | MEM_VERSION_PATCH)

#define MEM_VERSION_STRING "0.6.3"

#define MEM_MIN_DOS_VERSION 0x000800

/**
* @brief   Version of MEM.LIB as built.
*
* Packed as 0xMMmm: major in the high byte, minor in the low byte.
* Compare with the MEM_VERSION macro to detect a header/library mismatch.
*/
unsigned int mem_version();

/**
* @brief   Full version string of MEM.LIB as built, e.g. "1.2.3".
*
* Includes the patch number, which mem_version() omits.
*/
const char* mem_version_string();

#endif
