// Basic pixel shader
static const float maxAmplitude = 100.0f;
static const float gravitational_constant = 9.8f;
static const float windSpeed = 10.0f;

Texture2D noiseTexture : register(t0);
SamplerState noiseSampler : register(s0);

struct InputType
{
    float4 position : SV_Position;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
};

float phillipsSpectrum(const float2 wave, const float2 wind)
{
    const float frequency = length(wave);
    const float2 waveDirection = normalize(wave);
    const float2 windDirection = normalize(wind);
    const float windEffect = dot(waveDirection, windDirection);
	
    const float velocityTerm = pow(length(wind), 2) / gravitational_constant; 
    
    const float exponent = exp(-1.0f / pow(frequency * velocityTerm, 2));
    const float amplitude = ((maxAmplitude * exponent) / pow(frequency, 4)) * pow(windEffect, 2);
	
    return amplitude;
}

float4 main(InputType input) : SV_TARGET
{
    const float2 wind = normalize(float2(1.0f, 0.0f)) * windSpeed;
    const float4 noise = normalize(noiseTexture.Sample(noiseSampler, input.tex));
    const float4 amplitude = (1/sqrt(2.0f)) * noise * sqrt(phillipsSpectrum(input.worldPosition.xz, wind));
        
    return amplitude;
}