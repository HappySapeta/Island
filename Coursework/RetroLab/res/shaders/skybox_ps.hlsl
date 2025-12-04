// Skybox pixel shader

TextureCube skyboxTexture0 : register(t0);
SamplerState skyboxSampler0 : register(s0);

struct InputType
{
    float4 projectedPosition : SV_POSITION;
    float3 modelPosition : POSITION0;
    float2 tex : TEXCOORD0;
};

float4 main(InputType input) : SV_TARGET
{
    float4 color = skyboxTexture0.Sample(skyboxSampler0, input.modelPosition);
    return color;
}