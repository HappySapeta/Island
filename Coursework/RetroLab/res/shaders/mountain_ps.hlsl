// Basic pixel shader

Texture2D mountainTexture0 : register(t0);
SamplerState sampler0 : register(s0);

struct InputType
{
    float4 position : SV_Position;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
};

float4 main(InputType input) : SV_TARGET
{
    float4 color = mountainTexture0.Sample(sampler0, input.tex);
    return float4(color.r, color.r, color.r, 1.0f);
}