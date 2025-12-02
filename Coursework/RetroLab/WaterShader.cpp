#include "src/WaterShader.h"

WaterShader::WaterShader(
	ID3D11Device* device, HWND hwnd, 
	const wchar_t* vertexShader, const wchar_t* pixelShader,
	const wchar_t* hullShader, const wchar_t* domainShader)
	:BaseShader(device, hwnd)
{
	WaterShader::initShader(vertexShader, pixelShader, hullShader, domainShader);
}

void WaterShader::initShader(const wchar_t* vertexShader, const wchar_t* pixelShader, const wchar_t* hullShader, const wchar_t* domainShader)
{
	loadVertexShader(vertexShader);
	loadPixelShader(pixelShader);
	loadHullShader(hullShader);
	loadDomainShader(domainShader);
	
	// Create matrix buffer.
	{
		D3D11_BUFFER_DESC matrixBufferDesc;
		matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
		matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		matrixBufferDesc.MiscFlags = 0;
		matrixBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&matrixBufferDesc, nullptr, &matrixBuffer);
	}
	
	// Create tessellation factor buffer.
	{
		D3D11_BUFFER_DESC tessFactorBufferDesc;
		tessFactorBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		tessFactorBufferDesc.ByteWidth = sizeof(TessellationFactorBufferType);
		tessFactorBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		tessFactorBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		tessFactorBufferDesc.MiscFlags = 0;
		tessFactorBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&tessFactorBufferDesc, nullptr, &tessFactorBuffer);
	}
	
	// Create time buffer.
	{
		D3D11_BUFFER_DESC timeBufferDesc;
		timeBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		timeBufferDesc.ByteWidth = sizeof(TimeBufferType);
		timeBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		timeBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		timeBufferDesc.MiscFlags = 0;
		timeBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&timeBufferDesc, nullptr, &timeBuffer);
	}
	
	// Create diffuse texture sampler
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.MipLODBias = 0.0f;
		samplerDesc.MaxAnisotropy = 1;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.MinLOD = 0;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		renderer->CreateSamplerState(&samplerDesc, &noiseSamplerState);
	}
}

void WaterShader::setShaderParameters(
	ID3D11DeviceContext* deviceContext, const XMMATRIX& worldMatrix,
	const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix, const XMINT2& tessellationFactors,
	ID3D11ShaderResourceView* noiseTexture, const float simTime)
{
	D3D11_MAPPED_SUBRESOURCE mappedSubresource;
	HRESULT result;
	
	// Set matrix buffer in domain shader.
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
		deviceContext->DSSetConstantBuffers(0, 1, &matrixBuffer);
	}
	
	// Set tessellation factor buffer in hull shader.
	{
		result = deviceContext->Map(tessFactorBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		TessellationFactorBufferType* bufferPtr = static_cast<TessellationFactorBufferType*>(mappedSubresource.pData);
		bufferPtr->tessellationFactors = tessellationFactors;
		bufferPtr->padding = XMINT2(0,0);
	
		deviceContext->Unmap(tessFactorBuffer, 0);
		deviceContext->HSSetConstantBuffers(0, 1, &tessFactorBuffer);
	}
	
	// Set time buffer in pixel shader.
	{
		result = deviceContext->Map(timeBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		TimeBufferType* bufferPtr = static_cast<TimeBufferType*>(mappedSubresource.pData);
		bufferPtr->time = simTime;
		bufferPtr->padding = {0.0f, 0.0f, 0.0f};
	
		deviceContext->Unmap(timeBuffer, 0);
		deviceContext->PSSetConstantBuffers(0, 1, &timeBuffer);
	}
	
	// Set sampler in pixel shader.
	{
		deviceContext->PSSetShaderResources(0, 1, &noiseTexture);
		deviceContext->PSSetSamplers(0, 1, &noiseSamplerState);
	}
}