#include "common.h"
#include "missing.h"

#include <memory>
#include <cctype>
#include <cstring>

#if not HAVE_MEMICMP
int
memicmp( const void* s1, const void* s2, size_t len )
{
    const auto x1 = std::make_unique<char[]>(len);
    const auto x2 = std::make_unique<char[]>(len);

    for (size_t i = 0; i < len; ++i) {
        x1[i] = tolower(static_cast<const char*>(s1)[i]);
        x2[i] = tolower(static_cast<const char*>(s2)[i]);
    }
    return memcmp(x1.get(), x2.get(), len);
}
#endif


// Asciiverse: stricmp() and strnicmp() compare in place. The fallbacks
// copied lowercased characters into buffers of strlen() (or n) bytes, with
// no room for the terminating '\0' and filled only up to the shorter
// string, then compared the buffers with strcmp(), which read uninitialised
// heap: "us-ascii" could differ from "us-ascii". They are used where the C
// library has neither stricmp() nor strcasecmp(), as on Windows x64 with
// clang and UCRT, where TADS 3 then found no character map at all and
// crashed printing its warning about that.
#if (not HAVE_STRICMP and not HAVE_STRCASECMP) \
    or (not HAVE_STRNICMP and not HAVE_STRNCASECMP)
static int
compare_nocase( const char* s1, const char* s2, size_t n )
{
    for (size_t i = 0; i < n; ++i) {
        const int c1 = tolower(static_cast<unsigned char>(s1[i]));
        const int c2 = tolower(static_cast<unsigned char>(s2[i]));
        if (c1 != c2 or c1 == '\0') {
            return c1 - c2;
        }
    }
    return 0;
}
#endif


#if not HAVE_STRICMP
int
stricmp( const char* s1, const char* s2 )
{
#if HAVE_STRCASECMP
    return strcasecmp(s1, s2);
#else
    return compare_nocase(s1, s2, static_cast<size_t>(-1));
#endif
}
#endif


#if not HAVE_STRNICMP
int
strnicmp( const char* s1, const char* s2, size_t n )
{
#if HAVE_STRNCASECMP
    return strncasecmp(s1, s2, n);
#else
    return compare_nocase(s1, s2, n);
#endif
}
#endif
