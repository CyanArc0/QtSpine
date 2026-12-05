#pragma once
#include<spine/Skeleton.h>
#include"Version.hpp"

namespace SpineCompat
{
    inline void updateWorldTransform(spine::Skeleton& skeleton)
    {
#if SPINE_MAJOR_VERSION >= 4 and SPINE_MINOR_VERSION >= 2
        skeleton.updateWorldTransform(spine::Physics_Update);
#else
        skeleton.updateWorldTransform();
#endif
    }
}