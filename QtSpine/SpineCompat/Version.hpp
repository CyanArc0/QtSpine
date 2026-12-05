#pragma once

#if __has_include(<spine/Version.h>)

#include <spine/Version.h>

#else

#define SPINE_MAJOR_VERSION 3
#define SPINE_MINOR_VERSION 8
#define SPINE_VERSION_STRING "3.8"

#endif

#define SPINE_VERSION SPINE_MAJOR_VERSION.SPINE_MINOR_VERSION