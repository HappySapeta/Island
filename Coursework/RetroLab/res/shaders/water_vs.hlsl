static const int NUM_WAVES = 1;

cbuffer matrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

cbuffer timeBuffer : register(b1)
{
    float time;
    float3 padding1;
};

cbuffer paramsBuffer : register(b2)
{
    float4 frequencies[NUM_WAVES];
    float4 speeds[NUM_WAVES];
    float4 amplitudes[NUM_WAVES];
};

struct InputType
{
    float3 position : POSITION;
};

struct OutputType
{
    float4 position : SV_POSITION;
};

float getHeight(const float3 pos)
{
    float height = 0.0f;
    for (int w = 0; w < NUM_WAVES; ++w)
    {
        height += amplitudes[w].x * sin(pos.x * frequencies[w].x + time * speeds[w].x);
    }
    
    return height;
}

OutputType main(const InputType input)
{
    OutputType output;
    
    float waveHeight = getHeight(input.position);
    output.position = float4(input.position.x, input.position.y + waveHeight, input.position.z, 1.0f);
    output.position = mul(output.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    return output;
}