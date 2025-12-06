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
	
	shadowMap = std::make_unique<ShadowMap>(renderer->getDevice(), 2048, 2048);
	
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
	
	directionalLight1 = std::make_unique<Light>();
	directionalLight1->setAmbientColour(0.5f, 0.5f, 0.5f, 1.0f);
	directionalLight1->setDiffuseColour(0.5f, 0.5f, 0.5f, 1.0f);
	directionalLight1->setPosition(-50, 100.0f, -50.0f);
	directionalLight1->setDirection(1.0f, -1.0f, 1.0f);
	directionalLight1->generateOrthoMatrix(200, 200, 1.0f, 200.0f);
	
	directionalLight2 = std::make_unique<Light>();
	directionalLight2->setAmbientColour(0, 0, 0, 1);
	directionalLight2->setDiffuseColour(0, 0, 0, 1);
	directionalLight2->setPosition(50, 100.0f, -50.0f);
	directionalLight2->setDirection(-1.0f, -1.0f, 1.0f);
	directionalLight2->generateOrthoMatrix(200, 200, 1.0f, 200.0f);
	
	D3D11_RASTERIZER_DESC rasterizerStateDesc = {};
	rasterizerStateDesc.CullMode = D3D11_CULL_FRONT;
	rasterizerStateDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerStateDesc.DepthClipEnable = true;
	rasterizerStateDesc.FrontCounterClockwise = true;

	renderer->getDevice()->CreateRasterizerState(&rasterizerStateDesc, &skyboxRasterizerState);
	
	camera->setPosition(0.0f, 5.0f, -50.0f);
	camera->setRotation(0.0f, 0.0f, 0.0f);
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

bool App1::render()
{
	RenderDepth();
	
	// Clear the scene. (default blue colour)
	renderer->beginScene(0.39f, 0.58f, 0.92f, 1.0f);

	// Generate the view matrix based on the camera's position.
	camera->update();

	// Get the world, view, projection, and ortho matrices from the camera and Direct3D objects.
	XMMATRIX viewMatrix = camera->getViewMatrix();
	XMMATRIX projectionMatrix = renderer->getProjectionMatrix();

	RenderMountain(viewMatrix, projectionMatrix);
	RenderWater(viewMatrix, projectionMatrix);
	RenderSkybox(viewMatrix, projectionMatrix);
	
	// Render GUI
	gui();

	// Present the rendered scene to the screen.
	renderer->endScene();

	return true;
}

void App1::RenderDepth()
{
	shadowMap->BindDsvAndSetNullRenderTarget(renderer->getDeviceContext());
	
	directionalLight1->generateViewMatrix();
	XMMATRIX viewMatrix = directionalLight1->getViewMatrix();
	XMMATRIX projectionMatrix = directionalLight1->getOrthoMatrix();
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
		planeWorldMatrix, viewMatrix, 
		projectionMatrix, {mountainMinTess, mountainMaxTess},
		textureMgr->getTexture(MOUNTAIN_TEXTURE_NAME), textureMgr->getTexture(MOUNTAIN_HEIGHT_MAP_NAME),
		directionalLight1.get(), directionalLight2.get(), camera, shadowMap->getDepthMapSRV()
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
		directionalLight1.get(), directionalLight2.get(), camera,
		textureMgr->getTexture(SKYBOX_TEXTURE_NAME), shadowMap->getDepthMapSRV()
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
	ImGui::InputFloat("Water Plane Offest Y", &waterPlaneOffsetY);
	
	ImGui::Spacing();
	
	ImGui::SliderInt("Minimum Tessellation", &mountainMinTess, 1, 64);
	ImGui::SliderInt("Maximum Tessellation", &mountainMaxTess, 1, 64);
	ImGui::SliderInt("Water Tessellation", &waterTess, 1, 64);

	ImGui::Spacing();
	
	ImGui::SliderFloat("Wave Length Coefficients : a", &waveLengthCoeffs.x, 0.0f, 1.0f);
	ImGui::SliderFloat("Wave Length Coefficients : b", &waveLengthCoeffs.y, 0.0f, 1.0f);
	
	ImGui::SliderFloat("Wave Amplitude Coefficients : a", &waveAmplitudeCoeffs.x, 0.0f, 1.0f);
	ImGui::SliderFloat("Wave Amplitude Coefficients : b", &waveAmplitudeCoeffs.y, 0.0f, 1.0f);
	
	ImGui::SliderFloat("Wave Speed Coefficients : a", &waveSpeedCoeffs.x, 0.0f, 1.0f);
	ImGui::SliderFloat("Wave Speed Coefficients : b", &waveSpeedCoeffs.y, 0.0f, 1.0f);
	
	for (int w = 0; w < waveDirections.size(); ++w)
	{
		float buffer[2]{};
		{
			buffer[0] = waveDirections[w].x;
			buffer[1] = waveDirections[w].y;
		
			const std::string label = std::format("Wave {} Direction (X, Z)", w + 1);
			ImGui::InputFloat2(label.c_str(), buffer, 1, ImGuiInputTextFlags_AllowTabInput);
		
			waveDirections[w].x = buffer[0];
			waveDirections[w].y = buffer[1];
		}
		
		ImGui::Spacing();
	}
	
	if (ImGui::Button("Randomize Wave Directions", {300, 20}))
	{
		randomizeWaveDirections();
	}
	
	// Render UI
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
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
