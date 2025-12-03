#include "src/WaterShader.h"
#include <array>

static constexpr ParamsArray origins	{XMFLOAT4{ 0.0,   0.0, 0.0, 0.0 }, XMFLOAT4{ 0.0,  0.0,  0.0, 0.0 }, XMFLOAT4{ 0.0,  0.0, 0.0, 0.0 }, XMFLOAT4{ 0.0,  0.0, 0.0, 0.0 }};
static constexpr ParamsArray directions	{XMFLOAT4{ 1.0,   0.0, 0.0, 0.0 }, XMFLOAT4{ 1.0,  0.0, -1.0, 0.0 }, XMFLOAT4{ 1.0,  0.0, 0.0, 0.0 }, XMFLOAT4{ 0.0,  0.0, 1.0, 0.0 }};
static constexpr ParamsArray amplitudes	{XMFLOAT4{ 1.0,   0.0, 0.0, 0.0 }, XMFLOAT4{ 0.5,  0.0,  0.0, 0.0 }, XMFLOAT4{ 0.2,  0.0, 0.0, 0.0 }, XMFLOAT4{ 0.1,  0.0, 0.0, 0.0 }};
static constexpr ParamsArray waveLengths{XMFLOAT4{ 100.0, 0.0, 0.0, 0.0 }, XMFLOAT4{ 20.0, 0.0,  0.0, 0.0 }, XMFLOAT4{ 10.0, 0.0, 0.0, 0.0 }, XMFLOAT4{ 1.0,  0.0, 0.0, 0.0 }};
static constexpr ParamsArray speeds		{XMFLOAT4{ 20.0,  0.0, 0.0, 0.0 }, XMFLOAT4{ 10.0, 0.0,  0.0, 0.0 }, XMFLOAT4{ 5.0,  0.0, 0.0, 0.0 }, XMFLOAT4{ 2.0,  0.0, 0.0, 0.0 }};
 
WaterShader::WaterShader
(
	ID3D11Device* device, HWND hwnd,
	const wchar_t* vertexShader, const wchar_t* pixelShader, 
	const wchar_t* hullShader, const wchar_t* domainShader
)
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
	
	// Create params buffer
	{
		D3D11_BUFFER_DESC paramsBufferDesc;
		paramsBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		paramsBufferDesc.ByteWidth = sizeof(ParamsBufferType);
		paramsBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		paramsBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		paramsBufferDesc.MiscFlags = 0;
		paramsBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&paramsBufferDesc, nullptr, &paramsBuffer);
	}
}

void WaterShader::setShaderParameters
(
	ID3D11DeviceContext* deviceContext, 
	const XMMATRIX& worldMatrix, 
	const XMMATRIX& viewMatrix, 
	const XMMATRIX& projectionMatrix,
	const float simTime,
	const XMINT2& tessellationFactors
)
{
	D3D11_MAPPED_SUBRESOURCE mappedSubresource;
	
	// Set matrix buffer in domain shader.
	{
		const XMMATRIX transposeWorld = XMMatrixTranspose(worldMatrix);
		const XMMATRIX transposeView = XMMatrixTranspose(viewMatrix);
		const XMMATRIX transposeProjection = XMMatrixTranspose(projectionMatrix);
		
		deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		MatrixBufferType* bufferPtr = static_cast<MatrixBufferType*>(mappedSubresource.pData);
		bufferPtr->world = transposeWorld;
		bufferPtr->view = transposeView;
		bufferPtr->projection = transposeProjection;
	
		deviceContext->Unmap(matrixBuffer, 0);
		deviceContext->DSSetConstantBuffers(0, 1, &matrixBuffer);
	}
	
	// Set time buffer in domain shader.
	{
		deviceContext->Map(timeBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		TimeBufferType* bufferPtr = static_cast<TimeBufferType*>(mappedSubresource.pData);
		bufferPtr->time = simTime;
		bufferPtr->padding = XMFLOAT3(0.0f, 0.0f, 0.0f);
	
		deviceContext->Unmap(timeBuffer, 0);
		deviceContext->DSSetConstantBuffers(1, 1, &timeBuffer);
	}
	
	// Set params buffer in domain shader.
	{
		deviceContext->Map(paramsBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		ParamsBufferType* bufferPtr = static_cast<ParamsBufferType*>(mappedSubresource.pData);
		
		for (int w = 0; w < NUM_WAVES; ++w)
		{
			bufferPtr->origins[w] = origins[w];
			bufferPtr->directions[w] = directions[w];
			bufferPtr->amplitudes[w] = amplitudes[w];
			bufferPtr->waveLengths[w] = waveLengths[w];
			bufferPtr->speeds[w] = speeds[w];
		}
	
		deviceContext->Unmap(paramsBuffer, 0);
		deviceContext->DSSetConstantBuffers(2, 1, &paramsBuffer);
	}
	
	// Set tessellation factor buffer in hull shader.
	{
		deviceContext->Map(tessFactorBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		TessellationFactorBufferType* bufferPtr = static_cast<TessellationFactorBufferType*>(mappedSubresource.pData);
		bufferPtr->tessellationFactors = tessellationFactors;
		bufferPtr->padding = XMINT2(0,0);
	
		deviceContext->Unmap(tessFactorBuffer, 0);
		deviceContext->HSSetConstantBuffers(0, 1, &tessFactorBuffer);
	}
}