#pragma once
#include<tuple>
#include<cassert>
#include<spine/Skeleton.h>
#include"Version.hpp"

namespace SpineShim
{
    inline void update(spine::Skeleton& skeleton, float delta)
    {
#if SPINE_MAJOR_VERSION == 4 && SPINE_MINOR_VERSION == 1
#else
        skeleton.update(delta);
#endif
    }

    inline void updateWorldTransform(spine::Skeleton& skeleton)
    {
#if SPINE_MAJOR_VERSION >= 4 && SPINE_MINOR_VERSION >= 2
        skeleton.updateWorldTransform(spine::Physics_Update);
#else
        skeleton.updateWorldTransform();
#endif
    }

    inline void setupPoseSlots(spine::Skeleton& skeleton)
    {
#if SPINE_MAJOR_VERSION >= 4 && SPINE_MINOR_VERSION >= 3
        skeleton.setupPoseSlots();
#else
        skeleton.setSlotsToSetupPose();
#endif
    }
    
    inline std::tuple<float, float, float, float> getBounds(spine::Skeleton& skeleton)
    {
#if SPINE_MAJOR_VERSION >= 4 && SPINE_MINOR_VERSION >= 3
        float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
        skeleton.getBounds(x, y, w, h);
        return std::tuple{x,y,w,h};
#else
        float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
        spine::Vector<float> vertices;   // getBounds 的暂存缓冲
        skeleton.getBounds(x, y, w, h, vertices);
        return std::tuple{x,y,w,h};
#endif
    }
}