#pragma once
#include <TessellationMesh.h>

class QuadTessellationMesh : public BaseMesh
{
protected:
	struct SimpleVertex
	{
		XMFLOAT3 position;
	};
	
public:

	QuadTessellationMesh(ID3D11Device* device, ID3D11DeviceContext* deviceContext);;

protected:

	virtual void initBuffers(ID3D11Device* device) override;

public:

	void sendData(ID3D11DeviceContext* deviceContext, const D3D_PRIMITIVE_TOPOLOGY top) override;

};
