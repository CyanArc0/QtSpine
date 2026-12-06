#pragma once

#if __has_include(<spine/Vector.h>)

#include <spine/Vector.h>

#else

#include <spine/Array.h>
namespace spine
{
    template<typename type>
    using Vector = Array<type>;
}

#endif