#pragma once
#include <BaseShader.h>

class SimpleShader : public BaseShader
{
public:

	virtual ~SimpleShader() = default;

	SimpleShader(ID3D11Device* device, HWND hwnd, const wchar_t* vertexShader, const wchar_t* pixelShader);
	void setShaderParameters(ID3D11DeviceContext* deviceContext, const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix);
	
protected:

	
	virtual void initShader(const wchar_t*, const wchar_t*) override;
	
private:
	
	ID3D11Buffer* matrixBuffer;
};
