#include "src/WaterShader.h"

WaterShader::WaterShader(
	ID3D11Device* device, HWND hwnd, 
	const wchar_t* vertexShader, const wchar_t* pixelShader)
	:BaseShader(device, hwnd)
{
	WaterShader::initShader(vertexShader, pixelShader);
}

void WaterShader::setShaderParameters(
	ID3D11DeviceContext* deviceContext, const XMMATRIX& worldMatrix,
	const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix)
{
	D3D11_MAPPED_SUBRESOURCE mappedSubresource;
	HRESULT result;
	
	// Set matrix buffer in vertex shader.
	{
		const XMMATRIX transposeWorld = XMMatrixTranspose(worldMatrix);
		const XMMATRIX transposeView = XMMatrixTranspose(viewMatrix);
		const XMMATRIX transposeProjection = XMMatrixTranspose(projectionMatrix);
		
		result = deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		MatrixBufferType* matrixPtr = static_cast<MatrixBufferType*>(mappedSubresource.pData);
		matrixPtr->world = transposeWorld;
		matrixPtr->view = transposeView;
		matrixPtr->projection = transposeProjection;
	
		deviceContext->Unmap(matrixBuffer, 0);
		deviceContext->VSSetConstantBuffers(0, 1, &matrixBuffer);
	}
}

void WaterShader::initShader(const wchar_t* vertexShader, const wchar_t* pixelShader)
{
	loadVertexShader(vertexShader);
	loadPixelShader(pixelShader);
	
	// Create matrix buffer.
	D3D11_BUFFER_DESC matrixBufferDesc;
	matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
	matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	matrixBufferDesc.MiscFlags = 0;
	matrixBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&matrixBufferDesc, nullptr, &matrixBuffer);
}
