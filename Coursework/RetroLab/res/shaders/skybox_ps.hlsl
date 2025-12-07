// Skybox pixel shader

TextureCube skyboxTexture0 : register(t0);
SamplerState skyboxSampler0 : register(s0);

struct InputType
{
    float4 projectedPos : SV_POSITION;
    float4 viewPos : POSITION0;
    float3 modelPos : POSITION1;
    float2 tex : TEXCOORD0;
};

float4 main(InputType input) : SV_TARGET
{
    float4 finalColor = skyboxTexture0.Sample(skyboxSampler0, input.modelPos);
    finalColor.a = input.viewPos.z;
    return finalColor;
}