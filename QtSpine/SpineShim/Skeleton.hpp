#pragma once
#include<spine/Skeleton.h>
#include"Version.hpp"

namespace SpineShim
{
    inline void update(spine::Skeleton& skeleton, float delta)
    {
#if SPINE_MAJOR_VERSION != 4 or SPINE_MINOR_VERSION != 1
        skeleton.update(delta);
#endif
    }

    inline void updateWorldTransform(spine::Skeleton& skeleton)
    {
#if SPINE_MAJOR_VERSION >= 4 and SPINE_MINOR_VERSION >= 2
        skeleton.updateWorldTransform(spine::Physics_Update);
#else
        skeleton.updateWorldTransform();
#endif
    }

}