#ifndef TINYHTTPD_UTIL_H
#define TINYHTTPD_UTIL_H
#include "sds.h"

sds escapeJsonString(sds s, const char *p, size_t len);

#endif // TINYHTTPD_UTIL_H