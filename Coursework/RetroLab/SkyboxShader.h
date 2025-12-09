#pragma once
#include <BaseShader.h>

class SkyboxShader : public BaseShader
{
public:

	SkyboxShader(ID3D11Device* device, HWND hwnd, const wchar_t* vertexShaderFilename, const wchar_t* pixelShaderFilename);
	void setShaderParameters
	(
		ID3D11DeviceContext* deviceContext,
		const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix, 
		ID3D11ShaderResourceView* skyboxTexture
	);

protected:

	void initShader(const wchar_t*, const wchar_t*) override;
	
private:
	
	ID3D11SamplerState* skyboxSampler;
};
