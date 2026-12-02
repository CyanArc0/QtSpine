#pragma once
#include<cstddef>
#include<array>
#include<rhi/qrhi.h>
#include<spine/BlendMode.h>

namespace SpineBlend
{
    static_assert(spine::BlendMode_Normal == 0);
    static_assert(spine::BlendMode_Additive == 1);
    static_assert(spine::BlendMode_Multiply == 2);
    static_assert(spine::BlendMode_Screen == 3);

    inline constexpr std::size_t blendModeCount = 4;

    inline constexpr std::array<spine::BlendMode, blendModeCount> allBlendModes = {
        spine::BlendMode_Normal,
        spine::BlendMode_Additive,
        spine::BlendMode_Multiply,
        spine::BlendMode_Screen
    };

    constexpr QRhiGraphicsPipeline::TargetBlend targetBlend(spine::BlendMode blendMode)noexcept
    {
        QRhiGraphicsPipeline::TargetBlend blend;
        blend.enable = true;
        switch(blendMode) {
        case spine::BlendMode_Normal:
            blend.srcColor = QRhiGraphicsPipeline::One;
            blend.dstColor = QRhiGraphicsPipeline::OneMinusSrcAlpha;
            blend.srcAlpha = QRhiGraphicsPipeline::One;
            blend.dstAlpha = QRhiGraphicsPipeline::OneMinusSrcAlpha;
            break;
        case spine::BlendMode_Additive:
            blend.srcColor = QRhiGraphicsPipeline::One;
            blend.dstColor = QRhiGraphicsPipeline::One;
            blend.srcAlpha = QRhiGraphicsPipeline::One;
            blend.dstAlpha = QRhiGraphicsPipeline::One;
            break;
        case spine::BlendMode_Multiply:
            blend.srcColor = QRhiGraphicsPipeline::DstColor;
            blend.dstColor = QRhiGraphicsPipeline::OneMinusSrcAlpha;
            blend.srcAlpha = QRhiGraphicsPipeline::One;
            blend.dstAlpha = QRhiGraphicsPipeline::OneMinusSrcAlpha;
            break;
        case spine::BlendMode_Screen:
            blend.srcColor = QRhiGraphicsPipeline::One;
            blend.dstColor = QRhiGraphicsPipeline::OneMinusSrcColor;
            blend.srcAlpha = QRhiGraphicsPipeline::One;
            blend.dstAlpha = QRhiGraphicsPipeline::OneMinusSrcAlpha;
            break;
        }
        return blend;
    }
}