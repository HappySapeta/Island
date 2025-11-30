#include "QuadTessellationMesh.h"
#include <vector>

QuadTessellationMesh::QuadTessellationMesh(ID3D11Device* device, ID3D11DeviceContext* deviceContext, const uint32_t resolution)
{
	QuadTessellationMesh::resolution = max(1, resolution);
	QuadTessellationMesh::initBuffers(device);
}

void QuadTessellationMesh::initBuffers(ID3D11Device* device)
{
	vertexCount = (resolution + 1) * (resolution + 1);
	indexCount = (resolution * resolution) * 4;
	
	std::vector<SimpleVertex> vertices(vertexCount);
	std::vector<uint32_t> indices;
	indices.reserve(indexCount);

	const float edgeLength = 1.0f / resolution;
	XMFLOAT3 position((-static_cast<int>(resolution)/2.0f) * edgeLength, (resolution/2.0f) * edgeLength, 0.0f);
	
	for (uint32_t row = 0; row <= resolution; ++row)
	{
		for (uint32_t col = 0; col <= resolution; ++col)
		{
			const uint32_t index = col + (row * (resolution + 1));
			vertices[index].position = position;
			position.x += edgeLength;
			
			if (col < resolution && row < resolution)
			{
				indices.push_back({index});
				indices.push_back({index + (resolution + 1)});
				indices.push_back({index + (resolution + 2)});
				indices.push_back({index + 1});
			}
		}
		position.y -= edgeLength;
		position.x = ((-static_cast<int>(resolution)/2.0f)) * edgeLength;
	}
	
	// Set up the description of the static vertex buffer.
	D3D11_BUFFER_DESC vertexBufferDesc;
	{
		vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
		vertexBufferDesc.ByteWidth = sizeof(SimpleVertex) * vertexCount;
		vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		vertexBufferDesc.CPUAccessFlags = 0;
		vertexBufferDesc.MiscFlags = 0;
		vertexBufferDesc.StructureByteStride = 0;
	}
	
	// Give the subresource structure a pointer to the vertex data.
	D3D11_SUBRESOURCE_DATA vertexData;
	{
		vertexData.pSysMem = vertices.data();
		vertexData.SysMemPitch = 0;
		vertexData.SysMemSlicePitch = 0;
		
		// Now create the vertex buffer.
		device->CreateBuffer(&vertexBufferDesc, &vertexData, &vertexBuffer);
	}

	// Set up the description of the static index buffer.
	D3D11_BUFFER_DESC indexBufferDesc;
	{
		indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
		indexBufferDesc.ByteWidth = sizeof(uint32_t) * indexCount;
		indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
		indexBufferDesc.CPUAccessFlags = 0;
		indexBufferDesc.MiscFlags = 0;
		indexBufferDesc.StructureByteStride = 0;
	}
	
	// Give the subresource structure a pointer to the index data.
	D3D11_SUBRESOURCE_DATA indexData;
	{
		indexData.pSysMem = indices.data();
		indexData.SysMemPitch = 0;
		indexData.SysMemSlicePitch = 0;
		
		// Create the index buffer.
		device->CreateBuffer(&indexBufferDesc, &indexData, &indexBuffer);
	}
}

void QuadTessellationMesh::sendData(ID3D11DeviceContext* deviceContext, const D3D_PRIMITIVE_TOPOLOGY topology)
{
	unsigned int stride;
	unsigned int offset;

	stride = sizeof(SimpleVertex);
	offset = 0;

	deviceContext->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
	deviceContext->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);
	// Set the type of primitive that should be rendered from this vertex buffer, in this case control patch for tessellation.
	deviceContext->IASetPrimitiveTopology(topology);
}
