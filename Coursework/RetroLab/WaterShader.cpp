#include "src/WaterShader.h"

#include <Light.h>

#include "../DXFramework/camera.h"

WaterShader::WaterShader
(
	ID3D11Device* device, HWND hwnd,
	const wchar_t* vertexShader, 
	const wchar_t* hullShader, 
	const wchar_t* domainShader,
	const wchar_t* pixelShader
)
	:BaseShader(device, hwnd)
{
	WaterShader::initShader(vertexShader, hullShader, domainShader, pixelShader);
}

void WaterShader::initShader
(
	const wchar_t* vertexShader, 
	const wchar_t* hullShader, 
	const wchar_t* domainShader,
	const wchar_t* pixelShader
)
{
	loadVertexShader(vertexShader);
	loadHullShader(hullShader);
	loadDomainShader(domainShader);
	loadPixelShader(pixelShader);
	
	// Create matrix buffer.
	{
		D3D11_BUFFER_DESC matrixBufferDesc;
		matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		matrixBufferDesc.ByteWidth = sizeof(CustomMatrixBufferType);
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
	
	// Create directional light buffer
	{
		D3D11_BUFFER_DESC directionalLightBufferDesc;
		directionalLightBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		directionalLightBufferDesc.ByteWidth = sizeof(DirectionalLightBufferType);
		directionalLightBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		directionalLightBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		directionalLightBufferDesc.MiscFlags = 0;
		directionalLightBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&directionalLightBufferDesc, nullptr, &directionalLightBuffer);
	}
	
	// Create diffuse texture sampler
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
		samplerDesc.MipLODBias = 0;
		samplerDesc.MaxAnisotropy = 1;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.MinLOD = 0;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		renderer->CreateSamplerState(&samplerDesc, &skyboxSamplerState);
	}
	
	// Create camera buffer.
	{
		D3D11_BUFFER_DESC cameraBufferDesc;
		cameraBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		cameraBufferDesc.ByteWidth = sizeof(CameraBufferType);
		cameraBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		cameraBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		cameraBufferDesc.MiscFlags = 0;
		cameraBufferDesc.StructureByteStride = 0;
		renderer->CreateBuffer(&cameraBufferDesc, nullptr, &cameraBuffer);
	}
	
	// Sampler for shadow map sampling.
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
		samplerDesc.BorderColor[0] = 1.0f;
		samplerDesc.BorderColor[1] = 1.0f;
		samplerDesc.BorderColor[2] = 1.0f;
		samplerDesc.BorderColor[3] = 1.0f;
		renderer->CreateSamplerState(&samplerDesc, &shadowMapSamplerState);
	}
}

void WaterShader::setShaderParameters
(
	ID3D11DeviceContext* deviceContext,
	const XMMATRIX& worldMatrix,
	const XMMATRIX& viewMatrix,
	const XMMATRIX& projectionMatrix,
	const float simTime,
	const XMINT2& tessellationFactors,
	const vector<XMFLOAT2>& waveDirections,
	const vector<float>& waveAmplitudes,
	const vector<float>& waveLengths,
	const vector<float>& waveSpeeds,
	const XMFLOAT4 ambientColor, const XMFLOAT4 diffuseColor,
	Light* directionalLight1, Light* directionalLight2, Camera* camera,
	ID3D11ShaderResourceView* skyboxTexture,
	ID3D11ShaderResourceView* shadowMap1, ID3D11ShaderResourceView* shadowMap2
)
{
	D3D11_MAPPED_SUBRESOURCE mappedSubresource;
	
	// Set matrix buffer in domain shader.
	{
		deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		CustomMatrixBufferType* bufferPtr = static_cast<CustomMatrixBufferType*>(mappedSubresource.pData);
		bufferPtr->worldMatrix = XMMatrixTranspose(worldMatrix);
		bufferPtr->viewMatrix = XMMatrixTranspose(viewMatrix);
		bufferPtr->projectionMatrix = XMMatrixTranspose(projectionMatrix);
		bufferPtr->lightViewMatrix1 = XMMatrixTranspose(directionalLight1->getViewMatrix());
		bufferPtr->lightProjectionMatrix1 = XMMatrixTranspose(directionalLight1->getOrthoMatrix());
		bufferPtr->lightViewMatrix2 = XMMatrixTranspose(directionalLight2->getViewMatrix());
		bufferPtr->lightProjectionMatrix2 = XMMatrixTranspose(directionalLight2->getOrthoMatrix());
	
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
			bufferPtr->directions[w] = XMFLOAT4(waveDirections[w].x, 0.0f, waveDirections[w].y, 0.0f);
			bufferPtr->amplitudes[w] = XMFLOAT4(waveAmplitudes[w], 0.0f, 0.0f, 0.0f);
			bufferPtr->waveLengths[w] = XMFLOAT4(waveLengths[w], 0.0f, 0.0f, 0.0f);
			bufferPtr->speeds[w] = XMFLOAT4(waveSpeeds[w], 0.0f, 0.0f, 0.0f);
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
	
	// Set directional light buffer in pixel shader.
	{
		deviceContext->Map(directionalLightBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		DirectionalLightBufferType* bufferPtr = static_cast<DirectionalLightBufferType*>(mappedSubresource.pData);
		
		bufferPtr->ambientColor = ambientColor;
		bufferPtr->diffuseColor = diffuseColor;
		{
			XMFLOAT3 lightDirection = directionalLight1->getDirection();
			bufferPtr->lightDirection[0] = XMFLOAT4(lightDirection.x, lightDirection.y, lightDirection.z, 1.0f);
		}
		{
			XMFLOAT3 lightDirection = directionalLight2->getDirection();
			bufferPtr->lightDirection[1] = XMFLOAT4(lightDirection.x, lightDirection.y, lightDirection.z, 1.0f);
		}
		
		deviceContext->Unmap(directionalLightBuffer, 0);
		deviceContext->PSSetConstantBuffers(0, 1, &directionalLightBuffer);
	}
	
	// Set camera buffer in pixel shader.
	{
		deviceContext->Map(cameraBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
		CameraBufferType* bufferPtr = static_cast<CameraBufferType*>(mappedSubresource.pData);
		bufferPtr->cameraPosition = camera->getPosition();
		bufferPtr->padding = 0.0f;
		
		deviceContext->Unmap(cameraBuffer, 0);
		deviceContext->PSSetConstantBuffers(1, 1, &cameraBuffer);
	}
	
	// Set skybox texture and sampler in pixel shader.
	{
		deviceContext->PSSetShaderResources(0, 1, &skyboxTexture);
		deviceContext->PSSetSamplers(0, 1, &skyboxSamplerState);
		
		deviceContext->PSSetShaderResources(1, 1, &shadowMap1);
		deviceContext->PSSetShaderResources(2, 1, &shadowMap2);
		deviceContext->PSSetSamplers(1, 1, &shadowMapSamplerState);
	}
}