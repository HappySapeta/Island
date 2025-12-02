#pragma once
#include <BaseShader.h>

class WaterShader : public BaseShader
{
public:

	virtual ~WaterShader() = default;

	WaterShader
	(
		ID3D11Device* device, HWND hwnd, 
		const wchar_t* vertexShader, const wchar_t* pixelShader
	);
	
	void setShaderParameters(
		ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix,
		const XMMATRIX& projectionMatrix);

protected:

	virtual void initShader(const wchar_t*, const wchar_t*) override;

protected:

	struct TessellationFactorBufferType
	{
		XMINT2 tessellationFactors;
		XMINT2 padding;
	};

	struct CameraBufferType
	{
		XMMATRIX worldMatrix;
		XMFLOAT4 cameraPosition;
	};

private:

	ID3D11Buffer* matrixBuffer;
	ID3D11Buffer* tessFactorBuffer;
	ID3D11Buffer* cameraBuffer;
	ID3D11SamplerState* diffuseSamplerState;
	ID3D11SamplerState* heightMapSamplerState;
};

