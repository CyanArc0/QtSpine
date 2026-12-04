#pragma once
#include"SpinePlayer.h"
#include<QSGRenderNode>
#include<QVector2D>
#include<QVector>
#include<memory>
#include<map>
#include<vector>
#include<cstddef>
#include<cstdint>
#include<utility>
#include<bitset>
#include<array>
#include<rhi/qrhi.h>
#include<spine/spine.h>
#include"QtTextureLoader.hpp"
#include"SpineVertex.h"
#include"SpineBlend.hpp"

class SpinePlayer::SpineRenderer : public QSGRenderNode
{
    friend QSGNode* SpinePlayer::updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData* updateInfo);
public:
    virtual RenderingFlags flags() const override;
    virtual StateFlags changedStates() const override;

    virtual void prepare() override;
    virtual void render(const RenderState* state) override;
    virtual void releaseResources() override;

protected:
    void synchronize(SpinePlayer* item);

    void preparePipeline(QRhiRenderTarget* rt);
    void updateUbo(QRhiResourceUpdateBatch* rub);
    void buildGeometry();
    void updateGeometry(QRhiResourceUpdateBatch* rub);

    std::unique_ptr<QRhiGraphicsPipeline> createPipeline(QRhiRenderTarget* rt, QRhiShaderResourceBindings* layoutSrb, spine::BlendMode blendMode);
    QRhiSampler* acquireSampler(QtTextureLoader::Texture::SamplerState samplerState);
    QRhiTexture* acquireTexture(QtTextureLoader::Texture* texKey, QRhiResourceUpdateBatch* rub = nullptr);
    std::unique_ptr<QRhiShaderResourceBindings> createSrb(QRhiBuffer* ubo = nullptr, std::pair<QRhiTexture*, QRhiSampler*> texture_sampler = {});

private:
    struct FrameGroup {
        QtTextureLoader::Texture* texKey;
        spine::BlendMode blendMode;
        std::size_t indexOffset;
        std::size_t indexCount;
    };
    using Fingerprint = std::pair<int, QVector<quint32>>;
    enum class State : int8_t {Failed = -1, Pending = 0, Valid = 1};

    QRhi* m_rhi = nullptr;
    Fingerprint m_fingerprint = {};
    State m_geometryState = State::Pending;

    std::unique_ptr<QRhiBuffer> m_vbo;
    std::unique_ptr<QRhiBuffer> m_ibo;

    std::unique_ptr<QRhiBuffer> m_ubo;

    std::map<QtTextureLoader::Texture::SamplerState, std::unique_ptr<QRhiSampler>> m_samplerCache;
    std::map<QtTextureLoader::Texture*, std::unique_ptr<QRhiTexture>> m_textureCache;

    std::map<QtTextureLoader::Texture*, std::unique_ptr<QRhiShaderResourceBindings>> m_srbCache;

    std::array<std::unique_ptr<QRhiGraphicsPipeline>, SpineBlend::blendModeCount> m_pipelines;

    std::bitset<SpineBlend::blendModeCount> m_blendMask;
    spine::RenderCommand* m_renderCommands = nullptr;
    QVector2D m_transformScale, m_transformOffset;

    std::vector<SpineVertex> m_vertexData;
    std::vector<uint32_t> m_indexData;
    std::vector<FrameGroup> m_frameGroups;
};