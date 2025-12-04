#include "App1.h"

#include <format>

const wchar_t* MOUNTAIN_TEXTURE_NAME = L"mountain";
const wchar_t* MOUNTAIN_TEXTURE_PATH = L"res/mountain.png";

const wchar_t* MOUNTAIN_HEIGHT_MAP_NAME = L"heightMap";
const wchar_t* MOUNTAIN_HEIGHT_MAP_PATH = L"res/heightMap.png";

const wchar_t* BASIC_VERTEX_SHADER_NAME = L"basic_vs.cso";
const wchar_t* MOUNTAIN_HULL_SHADER_NAME = L"mountain_hs.cso";
const wchar_t* MOUNTAIN_DOMAIN_SHADER_NAME = L"mountain_ds.cso";
const wchar_t* MOUNTAIN_PIXEL_SHADER_NAME = L"mountain_ps.cso";
const wchar_t* WATER_HULL_SHADER_NAME = L"water_hs.cso";
const wchar_t* WATER_DOMAIN_SHADER_NAME = L"water_ds.cso";
const wchar_t* WATER_PIXEL_SHADER_NAME = L"water_ps.cso";

constexpr int MOUNTAIN_PLANE_SIZE = 40;
constexpr int WATER_PLANE_SIZE = 160;
constexpr int PLANE_RESOLUTION = 5;
constexpr int WATER_PLANE_RESOLUTION = 20;
constexpr float SIM_SPEED = 0.01f;

void App1::init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input *in, bool VSYNC, bool FULL_SCREEN)
{
	// Call super/parent init function (required!)
	BaseApplication::init(hinstance, hwnd, screenWidth, screenHeight, in, VSYNC, FULL_SCREEN);
	
	textureMgr->loadTexture(MOUNTAIN_TEXTURE_NAME, MOUNTAIN_TEXTURE_PATH);
	textureMgr->loadTexture(MOUNTAIN_HEIGHT_MAP_NAME, MOUNTAIN_HEIGHT_MAP_PATH);
	
	mountainPlane = std::make_unique<QuadTessellationMesh>(renderer->getDevice(), renderer->getDeviceContext(), PLANE_RESOLUTION);
	waterPlane = std::make_unique<QuadTessellationMesh>(renderer->getDevice(), renderer->getDeviceContext(), WATER_PLANE_RESOLUTION);
	
	mountainShader = std::make_unique<MountainShader>
	(
		renderer->getDevice(), hwnd, 
		BASIC_VERTEX_SHADER_NAME, 
		MOUNTAIN_PIXEL_SHADER_NAME, 
		MOUNTAIN_HULL_SHADER_NAME, 
		MOUNTAIN_DOMAIN_SHADER_NAME
	);
	
	waterShader = std::make_unique<WaterShader>
	(
		renderer->getDevice(), hwnd,
		BASIC_VERTEX_SHADER_NAME, 
		WATER_PIXEL_SHADER_NAME, 
		WATER_HULL_SHADER_NAME, 
		WATER_DOMAIN_SHADER_NAME
	);
	
	camera->setPosition(0.0f, 10.0f, -10.0f);
	camera->setRotation(45.0f, 0.0f, 0.0f);
	camera->update();
}

bool App1::frame()
{
	bool result;

	simTime += SIM_SPEED;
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

void App1::RenderMountain(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const
{
	XMMATRIX planeWorldMatrix = renderer->getWorldMatrix();
	planeWorldMatrix *= XMMatrixScaling(static_cast<float>(MOUNTAIN_PLANE_SIZE), static_cast<float>(MOUNTAIN_PLANE_SIZE), 1.0f);
	planeWorldMatrix *= XMMatrixRotationRollPitchYaw(XM_PI / 2, 0.0f, 0.0f);
		
	mountainPlane->sendData(renderer->getDeviceContext(), D3D11_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST);
	mountainShader->setShaderParameters
	(
		renderer->getDeviceContext(), 
		planeWorldMatrix, viewMatrix, 
		projectionMatrix, {mountainMinTess, mountainMaxTess},
		textureMgr->getTexture(MOUNTAIN_TEXTURE_NAME), textureMgr->getTexture(MOUNTAIN_HEIGHT_MAP_NAME), camera->getPosition()
	);
	mountainShader->render(renderer->getDeviceContext(), mountainPlane->getIndexCount());
}

void App1::RenderWater(const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix) const
{
	XMMATRIX waterWorldMatrix = renderer->getWorldMatrix();
	waterWorldMatrix *= XMMatrixScaling(static_cast<float>(WATER_PLANE_SIZE), static_cast<float>(WATER_PLANE_SIZE), 1.0f);
	waterWorldMatrix *= XMMatrixRotationRollPitchYaw(XM_PI / 2, 0.0f, 0.0f);
	waterWorldMatrix *= XMMatrixTranslation(0.0f, 1.0f, 0.0f);
		
	waterPlane->sendData(renderer->getDeviceContext(), D3D11_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST);
	waterShader->setShaderParameters
	(
		renderer->getDeviceContext(), 
		waterWorldMatrix, viewMatrix, projectionMatrix, 
		simTime,
		XMINT2{waterTess, waterTess},
		waveDirections,
		waveAmplitudes,
		waveLengths,
		waveSpeeds
	);
	waterShader->render(renderer->getDeviceContext(), waterPlane->getIndexCount());
}

bool App1::render()
{
	// Clear the scene. (default blue colour)
	renderer->beginScene(0.39f, 0.58f, 0.92f, 1.0f);

	// Generate the view matrix based on the camera's position.
	camera->update();

	// Get the world, view, projection, and ortho matrices from the camera and Direct3D objects.
	XMMATRIX viewMatrix = camera->getViewMatrix();
	XMMATRIX projectionMatrix = renderer->getProjectionMatrix();

	RenderMountain(viewMatrix, projectionMatrix);
	
	RenderWater(viewMatrix, projectionMatrix);
	
	// Render GUI
	gui();

	// Present the rendered scene to the screen.
	renderer->endScene();

	return true;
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
	
	ImGui::SliderInt("Minimum Tessellation", &mountainMinTess, 1, 64);
	ImGui::SliderInt("Maximum Tessellation", &mountainMaxTess, 1, 64);
	ImGui::SliderInt("Water Tessellation", &waterTess, 1, 64);

	ImGui::Spacing();
	
	if (ImGui::Button("Normalize Direction Inputs", {300, 20}))
	{
		for (int w = 0; w < NUM_WAVES; ++w)
		{
			// Normalize direction input.
			{
				XMFLOAT2 directionMem = XMFLOAT2(waveDirections[w][0], waveDirections[w][1]);
				XMVECTOR directionVec = XMVector2Normalize(XMLoadFloat2(&directionMem));
		
				XMStoreFloat2(&directionMem, directionVec);
				waveDirections[w][0] = directionMem.x;
				waveDirections[w][1] = directionMem.y;
			}
		}
	}
	
	for (int w = 0; w < NUM_WAVES; ++w)
	{
		std::string Label = std::format("Wave {} Direction (X, Z)", w + 1);
		ImGui::InputFloat2(Label.c_str(), waveDirections[w]);
		
		Label = std::format("Wave {} Wavelength", w + 1);
		ImGui::InputFloat(Label.c_str(), &waveLengths[w]);
		
		Label = std::format("Wave {} Amplitude", w + 1);
		ImGui::InputFloat(Label.c_str(), &waveAmplitudes[w]);
		
		Label = std::format("Wave {} Speed", w + 1);
		ImGui::InputFloat(Label.c_str(), &waveSpeeds[w]);
		
		ImGui::Spacing();
	}
	
	// Render UI
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

App1::~App1()
{
	// Run base application deconstructor
	BaseApplication::~BaseApplication();
}

