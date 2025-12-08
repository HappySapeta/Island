#include "App1.h"

#include <complex>
#include <format>

static float ExponentialRegression(const float x, const float a = 1.0f, const float b = 1.0f)
{
	return a * pow(b,x);
}

static float LinearRegression(const float x, const float a = 1.0f, const float b = 1.0f)
{
	return a * x + b;
}

void App1::init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input *in, bool VSYNC, bool FULL_SCREEN)
{
	// Call super/parent init function (required!)
	BaseApplication::init(hinstance, hwnd, screenWidth, screenHeight, in, VSYNC, FULL_SCREEN);
	
	initWaveCharacteristics(false);
	randomizeWaveDirections();
	
	textureMgr->loadTexture(MOUNTAIN_TEXTURE_NAME, MOUNTAIN_TEXTURE_PATH);
	textureMgr->loadTexture(MOUNTAIN_HEIGHT_MAP_NAME, MOUNTAIN_HEIGHT_MAP_PATH);
	textureMgr->loadTexture(SKYBOX_TEXTURE_NAME, SKYBOX_TEXTURE_PATH);
	
	mountainPlane = std::make_unique<QuadTessellationMesh>(renderer->getDevice(), renderer->getDeviceContext(), MOUNTAIN_RESOLUTION);
	waterPlane = std::make_unique<QuadTessellationMesh>(renderer->getDevice(), renderer->getDeviceContext(), WATER_RESOLUITON);
	skyboxCube = std::make_unique<CubeMesh>(renderer->getDevice(), renderer->getDeviceContext());
	screenMesh = std::make_unique<OrthoMesh>(renderer->getDevice(), renderer->getDeviceContext(), SCREEN_WIDTH, SCREEN_HEIGHT);
	
	shadowMap1 = std::make_unique<ShadowMap>(renderer->getDevice(), 2048, 2048);
	shadowMap2 = std::make_unique<ShadowMap>(renderer->getDevice(), 2048, 2048);
	
	mountainShader = std::make_unique<MountainShader>
	(
		renderer->getDevice(), hwnd, 
		BASIC_VERTEX_SHADER_NAME, 
		MOUNTAIN_HULL_SHADER_NAME, 
		MOUNTAIN_DOMAIN_SHADER_NAME,
		MOUNTAIN_PIXEL_SHADER_NAME 
	);
	
	depthShader = std::make_unique<MountainDepthShader>
	(
		renderer->getDevice(), hwnd,
		BASIC_VERTEX_SHADER_NAME,
		MOUNTAIN_DEPTH_HULL_SHADER_NAME,
		MOUNTAIN_DEPTH_DOMAIN_SHADER_NAME,
		BASIC_PIXEL_SHADER_NAME
	);
	
	waterShader = std::make_unique<WaterShader>
	(
		renderer->getDevice(), hwnd,
		BASIC_VERTEX_SHADER_NAME, 
		WATER_HULL_SHADER_NAME, 
		WATER_DOMAIN_SHADER_NAME,
		WATER_PIXEL_SHADER_NAME
	);
	
	skyboxShader = std::make_unique<SkyboxShader>
	(
		renderer->getDevice(), hwnd,
		SKYBOX_VERTEX_SHADER_NAME,
		SKYBOX_PIXEL_SHADER_NAME
	);
	
	textureShader = std::make_unique<TextureShader>
	(
		renderer->getDevice(), hwnd,
		SCREEN_VERTEX_SHADER_NAME,
		SCREEN_PIXEL_SHADER_NAME
	);
	
	directionalLight1 = std::make_unique<Light>();
	directionalLight1->generateOrthoMatrix(200.0f, 200.0f, 0.1f, 200.0f);
	
	directionalLight2 = std::make_unique<Light>();
	directionalLight2->generateOrthoMatrix(200.0f, 200.0f, 0.1f, 200.0f);
	
	updateLights();
	
	D3D11_RASTERIZER_DESC rasterizerStateDesc = {};
	rasterizerStateDesc.CullMode = D3D11_CULL_FRONT;
	rasterizerStateDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerStateDesc.DepthClipEnable = true;
	rasterizerStateDesc.FrontCounterClockwise = true;

	renderTexture = std::make_unique<RenderTexture>(renderer->getDevice(), SCREEN_WIDTH, SCREEN_HEIGHT, 0.1f, 1000.0f);
	renderer->getDevice()->CreateRasterizerState(&rasterizerStateDesc, &skyboxRasterizerState);
	
	camera->setPosition(50.0f, 20.0f, 10.0f);
	camera->setRotation(20.0f, -100.0f, 0.0f);
	camera->update();
}

void App1::initWaveCharacteristics(const bool repeat)
{
	waveDirections.resize(NUM_WAVES);
	waveLengths.resize(NUM_WAVES);
	waveAmplitudes.resize(NUM_WAVES);
	waveSpeeds.resize(NUM_WAVES);
	
	for (int w = 0; w < NUM_WAVES; ++w)
	{
		if (!repeat)
		{
			waveDirections[w] = {1.0f, 1.0f};
		}
		
		waveLengths[w] = ExponentialRegression(static_cast<float>(w), waveLengthCoeffs.x, waveLengthCoeffs.y);
		waveAmplitudes[w] = ExponentialRegression(static_cast<float>(w), waveAmplitudeCoeffs.x, waveAmplitudeCoeffs.y);
		waveSpeeds[w] = ExponentialRegression(static_cast<float>(w), waveSpeedCoeffs.x, waveSpeedCoeffs.y);
	}
}

bool App1::frame()
{
	bool result;

	initWaveCharacteristics(true);
	updateLights();
	updateSimTime();
	result = BaseApplication::frame();
	if (!result)
	{
		return false;
	}
	
	// Render the graphics.
	result = render();
	if (!result)
	{
		return false;
	}

	return true;
}

void App1::RenderMainPass()
{
	renderTexture->setRenderTarget(renderer->getDeviceContext());
	renderTexture->clearRenderTarget(renderer->getDeviceContext(), 0, 0, 0, 1);
	
	// Generate the view matrix based on the camera's position.
	camera->update();

	// Get the world, view, projection, and ortho matrices from the camera and Direct3D objects.
	XMMATRIX viewMatrix = camera->getViewMatrix();
	XMMATRIX projectionMatrix = renderer->getProjectionMatrix();

	RenderMountain(viewMatrix, projectionMatrix);
	RenderWater(viewMatrix, projectionMatrix);
	RenderSkybox(viewMatrix, projectionMatrix);
	
	renderer->setBackBufferRenderTarget();
}

void App1::RenderFinalPass()
{
	renderer->setZBuffer(false);
	const XMMATRIX worldMatrix = renderer->getWorldMatrix();
	const XMMATRIX orthoViewMatrix = camera->getOrthoViewMatrix(); 
	const XMMATRIX orthoMatrix = renderer->getOrthoMatrix();
	
	screenMesh->sendData(renderer->getDeviceContext());
	textureShader->setShaderParameters
	(
		renderer->getDeviceContext(), 
		worldMatrix, orthoViewMatrix, orthoMatrix,
		renderTexture->getShaderResourceView(),
		XMFLOAT4(fogColor[0], fogColor[1], fogColor[2], 1.0f), XMFLOAT3(fogParams[0], fogParams[1], fogIntensity)
	);
	textureShader->render(renderer->getDeviceContext(), screenMesh->getIndexCount());
	
	renderer->setZBuffer(true);
}

bool App1::render()
{
	RenderShadowMap(shadowMap1.get(), directionalLight1.get());
	RenderShadowMap(shadowMap2.get(), directionalLight2.get());
	
	// Clear the scene. (default blue colour)
	renderer->beginScene(0.39f, 0.58f, 0.92f, 1.0f);

	RenderMainPass();
	RenderFinalPass();
	
	// Render GUI
	gui();

	// Present the rendered scene to the screen.
	renderer->endScene();

	return true;
}

void App1::RenderShadowMap(ShadowMap* shadowMap, Light* light)
{
	shadowMap->BindDsvAndSetNullRenderTarget(renderer->getDeviceContext());
	
	light->generateViewMatrix();
	XMMATRIX viewMatrix = light->getViewMatrix();
	XMMATRIX projectionMatrix = light->getOrthoMatrix();
	XMMATRIX worldMatrix = renderer->getWorldMatrix();
	worldMatrix *= XMMatrixScaling(static_cast<float>(MOUNTAIN_PLANE_SIZE), static_cast<float>(MOUNTAIN_PLANE_SIZE), 1.0f);
	worldMatrix *= XMMatrixRotationRollPitchYaw(XM_PI / 2, 0.0f, 0.0f);
	 
	mountainPlane->sendData(renderer->getDeviceContext(), D3D11_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST);
	depthShader->setShaderParameters
	(
		renderer->getDeviceContext(), 
		worldMatrix, viewMatrix, projectionMatrix,
		{mountainMaxTess, mountainMaxTess}, 
		textureMgr->getTexture(MOUNTAIN_HEIGHT_MAP_NAME)
	);
	depthShader->render(renderer->getDeviceContext(), mountainPlane->getIndexCount());
	
	renderer->setBackBufferRenderTarget();
	renderer->resetViewport();
}

void App1::RenderMountain(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const
{
	if (!shouldRenderMountain)
	{
		return;
	}
	
	XMMATRIX planeWorldMatrix = renderer->getWorldMatrix();
	
	planeWorldMatrix *= XMMatrixScaling(static_cast<float>(MOUNTAIN_PLANE_SIZE), static_cast<float>(MOUNTAIN_PLANE_SIZE), 1.0f);
	planeWorldMatrix *= XMMatrixRotationRollPitchYaw(XM_PI / 2, 0.0f, 0.0f);
		
	mountainPlane->sendData(renderer->getDeviceContext(), D3D11_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST);
	mountainShader->setShaderParameters
	(
		renderer->getDeviceContext(), 
		planeWorldMatrix, viewMatrix, projectionMatrix, 
		{mountainMinTess, mountainMaxTess},
		textureMgr->getTexture(MOUNTAIN_TEXTURE_NAME), textureMgr->getTexture(MOUNTAIN_HEIGHT_MAP_NAME),
		XMFLOAT4{directionalLightAmbient}, XMFLOAT4{directionalLightDiffuse}, 
		directionalLight1.get(), directionalLight2.get(), 
		camera, 
		shadowMap1->getDepthMapSRV(), shadowMap2->getDepthMapSRV()
	);
	mountainShader->render(renderer->getDeviceContext(), mountainPlane->getIndexCount());
}

void App1::RenderWater(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const
{
	if (!shouldRenderWater)
	{
		return;
	}
	
	XMMATRIX waterWorldMatrix = renderer->getWorldMatrix();
	waterWorldMatrix *= XMMatrixScaling(static_cast<float>(WATER_PLANE_SIZE), static_cast<float>(WATER_PLANE_SIZE), 1.0f);
	waterWorldMatrix *= XMMatrixRotationRollPitchYaw(XM_PI / 2, 0.0f, 0.0f);
	waterWorldMatrix *= XMMatrixTranslation(0.0f, waterPlaneOffsetY, 0.0f);
		
	waterPlane->sendData(renderer->getDeviceContext(), D3D11_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST);
	waterShader->setShaderParameters
	(
		renderer->getDeviceContext(), 
		waterWorldMatrix, viewMatrix, projectionMatrix, 
		simTime,
		XMINT2{waterTess, waterTess},
		waveDirections, waveAmplitudes, waveLengths, waveSpeeds,
		XMFLOAT4(directionalLightAmbient), XMFLOAT4(directionalLightDiffuse),
		directionalLight1.get(), directionalLight2.get(), camera,
		textureMgr->getTexture(SKYBOX_TEXTURE_NAME), shadowMap1->getDepthMapSRV(), shadowMap2->getDepthMapSRV()
	);
	waterShader->render(renderer->getDeviceContext(), waterPlane->getIndexCount());
}

void App1::RenderSkybox(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix)
{
	if (!shouldRenderSkybox)
	{
		return;
	}
	
	XMMATRIX skyboxWorldMatrix = renderer->getWorldMatrix();
	skyboxWorldMatrix *= XMMatrixScaling(1000.0f, 1000.0f, 1000.0f);
	XMFLOAT3 cameraPosition = camera->getPosition();
	skyboxWorldMatrix *= XMMatrixTranslation(cameraPosition.x, cameraPosition.y, cameraPosition.z);
	
	renderer->getDeviceContext()->RSGetState(&defaultRasterizerState);
	renderer->getDeviceContext()->RSSetState(skyboxRasterizerState);
	
	skyboxCube->sendData(renderer->getDeviceContext());
	skyboxShader->setShaderParameters(renderer->getDeviceContext(), skyboxWorldMatrix, viewMatrix, projectionMatrix, textureMgr->getTexture(SKYBOX_TEXTURE_NAME));
	skyboxShader->render(renderer->getDeviceContext(), skyboxCube->getIndexCount());
	
	renderer->getDeviceContext()->RSSetState(defaultRasterizerState);
}

void App1::randomizeWaveDirections()
{
	std::mt19937 randomGenerator(randomDevice());
	std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);
	for (int w = 0; w < NUM_WAVES; ++w)
	{
		waveDirections[w].x = distribution(randomGenerator);
		waveDirections[w].y = distribution(randomGenerator);
			
		XMVECTOR directionVec = XMVector2Normalize(XMLoadFloat2(&waveDirections[w]));
		XMStoreFloat2(&waveDirections[w], directionVec);
	}
}

void App1::gui()
{
	// Force turn off unnecessary shader stages.
	renderer->getDeviceContext()->GSSetShader(NULL, NULL, 0);
	renderer->getDeviceContext()->HSSetShader(NULL, NULL, 0);
	renderer->getDeviceContext()->DSSetShader(NULL, NULL, 0);

	// Build UI
	ImGui::Text("FPS: %.2f", timer->getFPS());
	ImGui::Checkbox("Wireframe mode", &wireframeToggle);
	
	ImGui::Spacing();
	
	ImGui::Checkbox("Water", &shouldRenderWater);
	ImGui::Checkbox("Mountain", &shouldRenderMountain);
	ImGui::Checkbox("Skybox", &shouldRenderSkybox);
	
	ImGui::Spacing();
	
	ImGui::SliderInt("Minimum Tessellation", &mountainMinTess, 1, 64);
	ImGui::SliderInt("Maximum Tessellation", &mountainMaxTess, 1, 64);
	ImGui::SliderInt("Water Tessellation", &waterTess, 1, 64);
	
	ImGui::Spacing();
	
	ImGui::ColorEdit3("Fog color", fogColor);
	ImGui::SliderFloat2("Fog Near, End", fogParams, 1.0f, 1000.0f);
	ImGui::SliderFloat("Fog Intensity", &fogIntensity, 0.0f, 1.0f);

	ImGui::Spacing();
	
	ImGui::SliderFloat("Wave Length Coefficients : a", &waveLengthCoeffs.x, 0.0f, 1.0f);
	ImGui::SliderFloat("Wave Length Coefficients : b", &waveLengthCoeffs.y, 0.0f, 1.0f);
	ImGui::SliderFloat("Wave Amplitude Coefficients : a", &waveAmplitudeCoeffs.x, 0.0f, 1.0f);
	ImGui::SliderFloat("Wave Amplitude Coefficients : b", &waveAmplitudeCoeffs.y, 0.0f, 1.0f);
	ImGui::SliderFloat("Wave Speed Coefficients : a", &waveSpeedCoeffs.x, 0.0f, 1.0f);
	ImGui::SliderFloat("Wave Speed Coefficients : b", &waveSpeedCoeffs.y, 0.0f, 1.0f);
	
	if (ImGui::Button("Randomize Wave Directions", {300, 20}))
	{
		randomizeWaveDirections();
	}
	
	ImGui::Spacing();
	
	ImGui::ColorEdit3("Diffuse light", directionalLightDiffuse);
	ImGui::ColorEdit3("Ambient light", directionalLightAmbient);
	ImGui::SliderFloat3("Light 1 Position", lightPosition1, -100, 100, "%.0f");
	ImGui::SliderFloat3("Light 1 Direction", lightDirection1, -1, 1, "%.1f");
	ImGui::SliderFloat3("Light 2 Position", lightPosition2, -100, 100, "%.0f");
	ImGui::SliderFloat3("Light 2 Direction", lightDirection2, -1, 1, "%.1f");
	
	// Render UI
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

void App1::updateLights()
{
	directionalLight1->setAmbientColour( directionalLightAmbient[0], directionalLightAmbient[1], directionalLightAmbient[2], 1 );
	directionalLight1->setDiffuseColour( directionalLightDiffuse[0], directionalLightDiffuse[1], directionalLightDiffuse[2], 1 );
	directionalLight1->setDirection( lightDirection1[0], lightDirection1[1], lightDirection1[2]);
	directionalLight1->setPosition(lightPosition1[0], lightPosition1[1], lightPosition1[2]);
	
	directionalLight2->setAmbientColour( directionalLightAmbient[0], directionalLightAmbient[1], directionalLightAmbient[2], 1 );
	directionalLight2->setDiffuseColour( directionalLightDiffuse[0], directionalLightDiffuse[1], directionalLightDiffuse[2], 1 );
	directionalLight2->setDirection( lightDirection2[0], lightDirection2[1], lightDirection2[2]);
	directionalLight2->setPosition(lightPosition2[0], lightPosition2[1], lightPosition2[2]);
}

void App1::updateSimTime()
{
	simTime += SIM_SPEED;
}

App1::~App1()
{
	skyboxRasterizerState->Release();
	// Run base application deconstructor
	BaseApplication::~BaseApplication();
}
