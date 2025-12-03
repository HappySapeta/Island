// Water pixel shader

struct InputType
{
    float4 position : SV_Position;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
};

float4 main(InputType input) : SV_TARGET
{
    return float4(1.0f, input.position.y, 1.0f, 1.0f);
}