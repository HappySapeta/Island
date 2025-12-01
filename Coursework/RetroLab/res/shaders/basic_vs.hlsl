// Basic vertex shader

struct InputType
{
    float3 position : POSITION;
};

struct OutputType
{
    float3 position : POSITION;
};

OutputType main(const InputType input)
{
    OutputType output;
    output.position = input.position;
    return output;
}