// Application.h
#ifndef _APP1_H
#define _APP1_H

// Includes
#include <vector>
#include <random>

#include "DXF.h"
#include "src/MountainShader.h"
#include "src/QuadTessellationMesh.h"
#include "src/SkyboxShader.h"
#include "src/WaterShader.h"


class App1 : public BaseApplication
{
public:

	~App1();
	void init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input* in, bool VSYNC, bool FULL_SCREEN);
	bool frame();

protected:
	
	void updateSimTime();
	void initWaveCharacteristics(const bool repeat);
	void RenderMountain(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const;
	void RenderWater(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const;
	void RenderSkybox(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix);
	bool render();
	void randomizeWaveDirections();
	void gui();
	
protected:
	
	std::unique_ptr<QuadTessellationMesh> mountainPlane;
	std::unique_ptr<QuadTessellationMesh> waterPlane;
	std::unique_ptr<MountainShader> mountainShader;
	std::unique_ptr<CubeMesh> skyboxCube;
	std::unique_ptr<WaterShader> waterShader;
	std::unique_ptr<SkyboxShader> skyboxShader;
	std::unique_ptr<Light> directionalLight;

private:
	
#pragma region Imgui Variables
	
	bool shouldRenderWater = true;
	bool shouldRenderMountain = true;
	bool shouldRenderSkybox = true;
	
	float waterPlaneOffsetY = 2.5f;
	
	int mountainMinTess = 8;
	int mountainMaxTess = 64;
	int waterTess = 64;
	
	std::vector<XMFLOAT2> waveDirections;
	XMFLOAT2 waveLengthCoeffs = {0.863f, 0.841f};
	XMFLOAT2 waveAmplitudeCoeffs = {0.476f, 0.906f};
	XMFLOAT2 waveSpeedCoeffs = {0.120f, 0.875f};
#pragma endregion
	
	std::vector<float> waveLengths;
	std::vector<float> waveAmplitudes;
	std::vector<float> waveSpeeds;
	
	float simTime = 0.0f;
	
	std::random_device randomDevice;
};

#endif