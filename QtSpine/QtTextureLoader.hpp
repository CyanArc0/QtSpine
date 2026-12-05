#pragma once
#include<spine/TextureLoader.h>
#include<spine/Atlas.h>
#include<spine/SpineString.h>
#include<QImage>
#include<QString>
#include<QColorSpace>
#include"qspine_cast.hpp"
#include"error_handling.hpp"
#include"SpineCompat/AtlasPage.hpp"

class QtTextureLoader : public spine::TextureLoader
{
public:
    struct Texture : QImage
    {
        struct SamplerState {
            spine::TextureFilter minFilter = spine::TextureFilter_Linear;
            spine::TextureFilter magFilter = spine::TextureFilter_Linear;
            spine::TextureWrap uWrap = spine::TextureWrap_ClampToEdge;
            spine::TextureWrap vWrap = spine::TextureWrap_ClampToEdge;
            friend auto operator<=>(SamplerState,SamplerState) = default;
        };
        SamplerState samplerState;
        explicit Texture(QImage image, SamplerState state = {spine::TextureFilter_Linear, spine::TextureFilter_Linear, spine::TextureWrap_ClampToEdge, spine::TextureWrap_ClampToEdge})
            : QImage(std::move(image)), samplerState(state) {}
    };

    virtual void load(spine::AtlasPage& page, const spine::String& path)override
    {
        using namespace Qt::StringLiterals;
        // Load texture from path
        const QString filepath = qspine_cast<QString>(path);
        QImage image(filepath);
        if(image.isNull())[[unlikely]] {
            error_handling::warn(u"Spine: failed to load texture "_s + filepath);
            SpineCompat::setRendererObject(page, nullptr);
            return;
        }

        image = image.convertToFormat(QImage::Format_RGBA8888);
        if(SpineCompat::isPMA(page))
            image.reinterpretAsFormat(QImage::Format_RGBA8888_Premultiplied);
        image.convertToColorSpace(QColorSpace::SRgb);
        image = image.convertToFormat(QImage::Format_RGBA8888_Premultiplied);

        // Store the texture in the page
        Texture::SamplerState state {
            .minFilter = page.minFilter,
            .magFilter = page.magFilter,
            .uWrap = page.uWrap,
            .vWrap = page.vWrap };
        Texture* texture = new Texture(std::move(image), state);
        SpineCompat::setRendererObject(page, texture);

        // Set texture dimensions (required)
        page.width  = texture->width();
        page.height = texture->height();
    }

    virtual void unload(void* texture)override
    {
        // Unload the texture
        delete static_cast<Texture*>(texture);
    }
};