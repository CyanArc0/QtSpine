#pragma once
#include<spine/Atlas.h>
#include"Version.hpp"

namespace SpineShim
{
    inline void setRendererObject(spine::AtlasPage& page, void* texture)noexcept
    {
#if SPINE_MAJOR_VERSION >= 4 && SPINE_MINOR_VERSION >= 0
        page.texture = texture;
#else
        page.setRendererObject(texture);
#endif
    }

    inline bool isPMA(spine::AtlasPage& page)noexcept
    {
#if SPINE_MAJOR_VERSION >= 4 && SPINE_MINOR_VERSION >= 0
        return page.pma;
#else
        return true;
#endif
    }
}