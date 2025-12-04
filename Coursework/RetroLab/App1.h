// Application.h
#ifndef _APP1_H
#define _APP1_H

// Includes
#include <array>

#include "DXF.h"
#include "src/MountainShader.h"
#include "src/QuadTessellationMesh.h"
#include "src/WaterShader.h"


class App1 : public BaseApplication
{
public:

	~App1();
	void init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input* in, bool VSYNC, bool FULL_SCREEN);
	bool frame();

protected:
	
	void RenderMountain(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const;
	void RenderWater(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const;
	bool render();
	void gui();
	
protected:
	
	std::unique_ptr<QuadTessellationMesh> mountainPlane;
	std::unique_ptr<QuadTessellationMesh> waterPlane;
	std::unique_ptr<MountainShader> mountainShader;
	std::unique_ptr<WaterShader> waterShader;

private:
	
	int mountainMinTess = 2;
	int mountainMaxTess = 64;
	int waterTess = 16;
	
	std::array<float[2], NUM_WAVES> waveDirections 
	{
		{
			{1, 0}, {1, 1}, {1, -1}, {1, 1}
		}
	};
	
	std::array<float, NUM_WAVES> waveLengths = {1.0f, 0.01f, 0.01f, 0.001f};
	std::array<float, NUM_WAVES> waveAmplitudes = {0.5, 0.1f, 0.1f, 0.05f};
	std::array<float, NUM_WAVES> waveSpeeds = {0.1f, 0.01f, 0.01f, 0.001f};
	
	float simTime = 0.0f;
};

#endif