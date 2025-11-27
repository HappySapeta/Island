// Basic pixel shader

struct InputType
{
    float4 position : SV_Position;
};

float4 main(InputType input) : SV_TARGET
{
    return float4(1.0f, 1.0f, 1.0f, 1.0f);
}