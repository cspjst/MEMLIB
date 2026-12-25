# MEMLIB historiography

Why MEMLIB is the way it is: what was considered, what the measurements said, and who decided. Chapters run in date order; times are GMT. Earlier chapters are only changed to correct facts.

MEMLIB handles DOS memory: an arena allocator, memory dumps and string tools. It vendors DOSLIB.

---

## 1. Founding in a day (11 Nov–Dec 2026, reconstruction)

*Reconstructed by Claude on 24 Dec 2026 from the git log, the README and the notes; no session discussed these decisions. Who decided is inferred from who committed.*

### 1.1 Origins
- The repo starts on 11 Nov 2026 and most of the library arrived that day: the DOS memory arena and utilities, DOSLIB vendored and linked, arena allocation and free fixed, the public `MEM` headers and library, and a fix to the ASCII dump's range. The version went from 0.6.0 to 0.6.2 the same day.
- Copyright years from 2024 in the headers and the README banner say the code is older than the repo; a starting version of 0.6 says the same.

### 1.2 Since
- **8 Dec:** `mem_version.c` updated.
- **13 Dec:** the agreement and `claude/` folder, the README's dependency table, and `MEM_MIN_DOS_VERSION` defined, so the build-time DOSLIB check could actually fail.
- 20 and 24 Dec: agreement updates only.

**What it adds up to:** MEMLIB is mature code brought into RETROLIB's layout in one day. It was the first library to vendor another (DOSLIB, 11 Nov) rather than use a git submodule; ENVLIB followed with BIOSLIB the next day.

**Sources:** MEMLIB git log (11 Nov–24 Dec 2026); README.md.in; `transfer.sh`; `claude/memlib-notes.md`.
