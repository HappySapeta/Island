#pragma once
#include <BaseShader.h>

class WaterShader : public BaseShader
{
public:

	virtual ~WaterShader() = default;
	
	WaterShader
	(
		ID3D11Device* device, HWND hwnd, 
		const wchar_t* vertexShader, const wchar_t* pixelShader,
		const wchar_t* hullShader, const wchar_t* domainShader
	);
	
	void setShaderParameters(
		ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix,
		const XMMATRIX& projectionMatrix, const XMINT2& tessellationFactors,
		ID3D11ShaderResourceView* noiseTexture, const float simTime);

protected:

	void initShader
	(
		const wchar_t* vertexShader, const wchar_t* pixelShader, 
		const wchar_t* hullShader, const wchar_t* domainShader
	);
	
	virtual void initShader(const wchar_t*, const wchar_t*) override {};

protected:

	struct TessellationFactorBufferType
	{
		XMINT2 tessellationFactors;
		XMINT2 padding;
	};
	
	struct TimeBufferType
	{
		float time;
		XMFLOAT3 padding;
	};

private:

	ID3D11Buffer* matrixBuffer;
	ID3D11Buffer* timeBuffer;
	ID3D11Buffer* tessFactorBuffer;
	ID3D11SamplerState* noiseSamplerState;
};

