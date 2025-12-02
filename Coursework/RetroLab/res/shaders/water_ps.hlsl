// Water pixel shader

static const float maxAmplitude = 10.0f;
static const float gravitational_constant = 9.8f;
static const float windSpeed = 10.0f;

Texture2D noiseTexture : register(t0);
SamplerState noiseSampler : register(s0);

cbuffer timeBuffer : register(b0)
{
    float time;
    float3 padding;
}

struct InputType
{
    float4 position : SV_POSITION;
    float4 worldPosition : POSITION1;
    float2 tex : TEXCOORD0;
};

float2 getConjugate(const float2 complex)
{
    return float2(complex.x, -complex.y);
}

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

float2 mulComplex(const float2 c1, const float2 c2)
{
    return float2(c1.x * c2.x - c1.y * c2.y, c1.x * c2.y + c1.y * c2.x);
}

float2 getComplexHeightFunction(const float amplitude, const float4 gaussianSample)
{
    return (1/sqrt(2)) * sqrt(amplitude) * float2(gaussianSample.x, gaussianSample.y);
}

float2 calculateConjugate(const float2 wave, const float2 wind, const float4 gaussianSample)
{
    const float dispersion = sqrt(length(wave) * gravitational_constant);
    const float2 complexHeight = getComplexHeightFunction(phillipsSpectrum(wave, wind), gaussianSample);
    const float2 complexConjugateHeight = getComplexHeightFunction(phillipsSpectrum(-wave, wind), gaussianSample);
    
    float2 complexDispersed = mulComplex(complexHeight, float2(cos(dispersion * time), sin(dispersion * time)));
    float2 conjugateDispersed = mulComplex(complexConjugateHeight, float2(cos(dispersion * time), -sin(dispersion * time)));
    
    return complexDispersed + conjugateDispersed;
}


float4 main(InputType input) : SV_TARGET
{
    float2 wind = normalize(float2(1.0f, 0.0f)) * windSpeed;
    
    const float4 noise = noiseTexture.Sample(noiseSampler, input.tex);
    float2 heightField = calculateConjugate(input.worldPosition.xz, wind, noise);
    return float4(heightField.x, heightField.y, 0.0f, 1.0f);
}