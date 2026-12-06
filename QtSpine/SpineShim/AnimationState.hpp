#pragma once
#include<spine/AnimationState.h>
#include"Version.hpp"

namespace SpineShim
{
    inline spine::TrackEntry* getCurrentTrack(spine::AnimationState& skeleton, std::size_t trackIndex)
    {
#if SPINE_MAJOR_VERSION >= 4 and SPINE_MINOR_VERSION >= 3
        return skeleton.getTrack(trackIndex);
#else
        return skeleton.getCurrent(trackIndex);
#endif
    }
    
    inline spine::Animation& getAnimation(spine::TrackEntry& skeleton)
    {
#if SPINE_MAJOR_VERSION >= 4 and SPINE_MINOR_VERSION >= 3
        return skeleton.getAnimation();
#else
        return *skeleton.getAnimation();
#endif
    }
}