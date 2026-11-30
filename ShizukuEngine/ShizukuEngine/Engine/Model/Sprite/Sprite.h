#pragma once
#include "Model/Model.h"
#include <wrl.h>

using Microsoft::WRL::ComPtr;

struct Material;

class Sprite : public Model {
public:
    Sprite();
    ~Sprite() override;

    void Initialization(ComPtr<ID3D12Device> device);



    void Draw(ID3D12GraphicsCommandList* cmdList,
        UINT instanceCount,
        UINT startInstanceLocation)override;

    void SetLeftTop(Vector2 leftTop) {
        textureLeftTop = leftTop;
    }

    void SetTexSize(Vector2 size){
        textureSize = size;
    }

    Vector2 GetLeftTop()const { return textureLeftTop; }
    Vector2 GetTexSize()const { return textureSize; }

private:

    Vector2 textureLeftTop = { 0.0f,0.0f };
    Vector2 textureSize = { 100.0f,100.0f };

    ComPtr<ID3D12Resource>   mPVertexResource;   
    ComPtr<ID3D12Resource>   mPMaterialResource; 

    D3D12_VERTEX_BUFFER_VIEW mVertexBufferView{};

    uint32_t Align256(uint32_t size)
    {
        return (size + 0xff) & ~0xff;
    }
};
