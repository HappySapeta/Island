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
#include "src/TextureShader.h"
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
	void RenderMainPass();
	void RenderMountain(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const;
	void RenderWater(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const;
	void RenderSkybox(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix);
	void RenderFinalPass();
	bool render();
	void RenderShadowMap(ShadowMap* shadowMap, Light* light);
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
	
	std::unique_ptr<ShadowMap> shadowMap1;
	std::unique_ptr<ShadowMap> shadowMap2;
	std::unique_ptr<RenderTexture> renderTexture;
	std::unique_ptr<MountainDepthShader> depthShader;
	std::unique_ptr<OrthoMesh> screenMesh;
	std::unique_ptr<TextureShader> textureShader;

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
	
	float lightDirection1[3] = {0.2f, -0.4f, -1.0f};
	float lightPosition1[3] =  {0.0f, 50.0f, 50.0f};
	float lightDirection2[3] = {-0.6f, -0.4f, -1.0f};
	float lightPosition2[3] =  {0.0f, 50.0f, 50.0f};
	float directionalLightDiffuse[4] = {1.0f, 1.0f, 1.0f, 1.0f};
	float directionalLightAmbient[4] = {0.01f, 0.01f, 0.01f, 1.0f};
	
	float fogColor[3] = {1, 1, 1};
	float fogParams[2] = {1.0f, 500.0f};
	float fogIntensity = 1.0f;
	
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