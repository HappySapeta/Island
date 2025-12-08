// Basic vertex shader

cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
}

struct InputType
{
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
};

struct OutputType
{
    float4 projectedPos : SV_POSITION;
    float4 viewPos : POSITION0;
    float3 modelPos : POSITION1;
    float2 tex : TEXCOORD0;
};

OutputType main(const InputType input)
{
    OutputType output;

    output.modelPos = input.position;
    
    output.projectedPos = mul(float4(input.position, 1.0f), worldMatrix);
    output.projectedPos = mul(output.projectedPos, viewMatrix);
    output.viewPos = output.projectedPos;
    output.projectedPos = mul(output.projectedPos, projectionMatrix);
    
    output.tex = input.tex;
    
    return output;
}