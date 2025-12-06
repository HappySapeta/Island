// Application.h
#ifndef _APP1_H
#define _APP1_H

// Includes
#include <vector>
#include <random>

#include "DXF.h"
#include "src/MountainDepthShader.h"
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
	
	void updateLights();
	void updateSimTime();
	void initWaveCharacteristics(const bool repeat);
	void RenderMountain(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const;
	void RenderWater(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const;
	void RenderSkybox(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix);
	bool render();
	void RenderShadowMap(Light* light);
	void randomizeWaveDirections();
	void gui();
	
protected:
	
	std::unique_ptr<QuadTessellationMesh> mountainPlane;
	std::unique_ptr<QuadTessellationMesh> waterPlane;
	std::unique_ptr<MountainShader> mountainShader;
	std::unique_ptr<CubeMesh> skyboxCube;
	std::unique_ptr<WaterShader> waterShader;
	std::unique_ptr<SkyboxShader> skyboxShader;
	std::unique_ptr<Light> directionalLight1;
	std::unique_ptr<Light> directionalLight2;
	
	std::unique_ptr<ShadowMap> shadowMap;
	std::unique_ptr<MountainDepthShader> depthShader;

private:
	
#pragma region Imgui Variables
	
	bool shouldRenderWater = true;
	bool shouldRenderMountain = true;
	bool shouldRenderSkybox = true;
	
	int mountainMinTess = 8;
	int mountainMaxTess = 64;
	int waterTess = 64;
	
	XMFLOAT2 waveLengthCoeffs = {0.153f, 0.872f};
	XMFLOAT2 waveAmplitudeCoeffs = {0.545f, 0.861f};
	XMFLOAT2 waveSpeedCoeffs = {0.146f, 0.895f};
	
	float light1Direction[3] = {1, -1, 1};
	float light1Ambient[3] = {0, 0, 0};
	float light1Diffuse[3] = {1, 1, 1};
	
	float light2Direction[3] = {-1, -1, 1};
	float light2Ambient[3] = {0, 0, 0};
	float light2Diffuse[3] = {1, 1, 1};
	
#pragma endregion
	
	float waterPlaneOffsetY = 2.5f;
	
	std::vector<XMFLOAT2> waveDirections;
	std::vector<float> waveLengths;
	std::vector<float> waveAmplitudes;
	std::vector<float> waveSpeeds;
	
	float simTime = 0.0f;
	
	std::random_device randomDevice;
	ID3D11RasterizerState* skyboxRasterizerState = nullptr;
	ID3D11RasterizerState* defaultRasterizerState = nullptr;
};

#endif