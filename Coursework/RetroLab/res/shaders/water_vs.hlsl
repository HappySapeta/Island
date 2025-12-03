static const int NUM_WAVES = 4;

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
    float4 origins[NUM_WAVES];
    float4 directions[NUM_WAVES];
    float4 amplitudes[NUM_WAVES];
    float4 waveLengths[NUM_WAVES];
    float4 speeds[NUM_WAVES];
};

struct InputType
{
    float3 position : POSITION;
};

struct OutputType
{
    float4 position : SV_POSITION;
};

float waveHeight(const float3 pos, const int w)
{
    const float2 displacement = pos.xz - origins[w].xz;
    const float position = dot(normalize(directions[w].xz), displacement);
    
    const float frequency = 2.0 / waveLengths[w].x;
    const float phaseConstant = speeds[w].x * frequency;
    const float amplitude = amplitudes[w].x;
    const float height = amplitude * sin((frequency * position) + (phaseConstant * time));
    
    return height;
}

float totalHeight(const float3 pos)
{
    float height = 0;
    
    for (int w = 0; w < NUM_WAVES; ++w)
    {
        height += waveHeight(pos, w);
    }
    
    return height;
}

OutputType main(const InputType input)
{
    OutputType output;
    
    float waveHeight = totalHeight(input.position);
    output.position = float4(input.position.x, input.position.y + waveHeight, input.position.z, 1.0f);
    output.position = mul(output.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    return output;
}