#pragma once
#include "Version.hpp"

#if __has_include(<spine/SkeletonRenderer.h>)

#include <spine/SkeletonRenderer.h>

#else

#if SPINE_MAJOR_VERSION == 4 and SPINE_MINOR_VERSION == 1
#define _slot_ slot
#define getRegionRendererObject(_attachment_) _attachment_->getRegion()->rendererObject
#else
#define _slot_ slot.getBone()
#define getRegionRendererObject(_attachment_) static_cast<AtlasRegion *>(_attachment_->getRendererObject())->page->getRendererObject();
#endif

#include "spine/SkeletonRenderer.h"

#undef _slot_
#undef getRegionRendererObject

#endif