// Water vertex shader

struct InputType
{
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
};

struct OutputType
{
    float3 position : POSITION;
    float2 tex : TEXCOORD0;
};

OutputType main(const InputType input)
{
    OutputType output;
    
    output.position = input.position;
    output.tex = input.tex;
    
    return output;
}