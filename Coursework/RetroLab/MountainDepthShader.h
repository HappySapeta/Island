#pragma once
#include <BaseShader.h>

class MountainDepthShader : public BaseShader
{
public:

	MountainDepthShader
	(
		ID3D11Device* device, HWND hwnd,
		const wchar_t* vertexShader, const wchar_t* hullShader, const wchar_t* domainShader, const wchar_t* pixelShader
	);
	
	void setShaderParameters
	(
		ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix,
		const XMMATRIX& projectionMatrix, const XMINT2& tessellationFactors,
		ID3D11ShaderResourceView* heightMapTexture 
	);

protected:

	void initShader(const wchar_t* vertexShader, const wchar_t* hullShader, const wchar_t* domainShader, const wchar_t* pixelShader);
	void initShader(const wchar_t*, const wchar_t*) override {};

private:
	
	ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* heightMapSampler;
	
};
