#define float32_t4 float4



struct VertexShaderOutput
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD;
    float3 normal : NORMAL0;
    float3 tangent : TANGENT0;
    float3 worldPosition : POSITION0;
    float4 color : COLOR0;
};

struct InstanceData
{
    row_major float4x4 WVP;
    row_major float4x4 World;
    float4 Color;
    float2 uvOffset;
    float2 uvSize;
};
