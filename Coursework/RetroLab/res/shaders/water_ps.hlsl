// Water pixel shader

struct InputType
{
    float4 position : SV_Position;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
};

float4 main(InputType input) : SV_TARGET
{
    float4 color = float4(input.normal.x, input.normal.y, input.normal.z, 1.0f);
    return color;
}