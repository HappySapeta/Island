#include "App1.h"

const wchar_t* NOISE_TEXTURE_NAME = L"noise";
const wchar_t* NOISE_TEXTURE_PATH = L"res/noise.png";

const wchar_t* MOUNTAIN_TEXTURE_NAME = L"mountain";
const wchar_t* MOUNTAIN_TEXTURE_PATH = L"res/mountain.png";

const wchar_t* MOUNTAIN_HEIGHT_MAP_NAME = L"heightMap";
const wchar_t* MOUNTAIN_HEIGHT_MAP_PATH = L"res/heightMap.png";

const wchar_t* BASIC_VERTEX_SHADER_NAME = L"basic_vs.cso";
const wchar_t* MOUNTAIN_HULL_SHADER_NAME = L"mountain_hs.cso";
const wchar_t* MOUNTAIN_DOMAIN_SHADER_NAME = L"mountain_ds.cso";
const wchar_t* MOUNTAIN_PIXEL_SHADER_NAME = L"mountain_ps.cso";

const wchar_t* WATER_VERTEX_SHADER_NAME = L"water_vs.cso";
const wchar_t* WATER_HULL_SHADER_NAME = L"water_hs.cso";
const wchar_t* WATER_DOMAIN_SHADER_NAME = L"water_ds.cso";
const wchar_t* WATER_PIXEL_SHADER_NAME = L"water_ps.cso";

constexpr int MOUNTAIN_PLANE_SIZE = 10;
constexpr uint32_t MOUNTAIN_RESOLUTION = 5;
constexpr int WATER_PLANE_SIZE = 10;
constexpr uint32_t WATER_RESOLUTION = 1;

void App1::init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input *in, bool VSYNC, bool FULL_SCREEN)
{
	// Call super/parent init function (required!)
	BaseApplication::init(hinstance, hwnd, screenWidth, screenHeight, in, VSYNC, FULL_SCREEN);
	
	textureMgr->loadTexture(NOISE_TEXTURE_NAME, NOISE_TEXTURE_PATH);
	textureMgr->loadTexture(MOUNTAIN_TEXTURE_NAME, MOUNTAIN_TEXTURE_PATH);
	textureMgr->loadTexture(MOUNTAIN_HEIGHT_MAP_NAME, MOUNTAIN_HEIGHT_MAP_PATH);
	
	mountainPlane = std::make_unique<QuadTessellationMesh>(renderer->getDevice(), renderer->getDeviceContext(), MOUNTAIN_RESOLUTION);
	waterPlane = std::make_unique<QuadTessellationMesh>(renderer->getDevice(), renderer->getDeviceContext(), WATER_RESOLUTION);
	
	mountainShader = std::make_unique<MountainShader>
	(
		renderer->getDevice(), hwnd, 
		BASIC_VERTEX_SHADER_NAME, MOUNTAIN_PIXEL_SHADER_NAME, 
		MOUNTAIN_HULL_SHADER_NAME, MOUNTAIN_DOMAIN_SHADER_NAME
	);
	
	waterShader = std::make_unique<WaterShader>
	(
		renderer->getDevice(), hwnd,
		WATER_VERTEX_SHADER_NAME, WATER_PIXEL_SHADER_NAME, 
		WATER_HULL_SHADER_NAME, WATER_DOMAIN_SHADER_NAME
	);
	
	camera->setPosition(0.0f, 10.0f, -10.0f);
	camera->setRotation(45.0f, 0.0f, 0.0f);
	//camera->setPosition(0.0f, 10.0f, 0.0f);
	//camera->setRotation(90.0f, 0.0f, 0.0f);
	camera->update();
}

bool App1::frame()
{
	bool result;

	result = BaseApplication::frame();
	if (!result)
	{
		return false;
	}
	
	simulationTime += 0.01f;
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
	// Clear the scene. (default blue colour)
	renderer->beginScene(0.39f, 0.58f, 0.92f, 1.0f);

	// Generate the view matrix based on the camera's position.
	camera->update();

	// Get the world, view, projection, and ortho matrices from the camera and Direct3D objects.
	XMMATRIX viewMatrix = camera->getViewMatrix();
	XMMATRIX projectionMatrix = renderer->getProjectionMatrix();

	// Render mountain
	{
		XMMATRIX planeWorldMatrix = renderer->getWorldMatrix();
		planeWorldMatrix *= XMMatrixScaling(static_cast<float>(MOUNTAIN_PLANE_SIZE), static_cast<float>(MOUNTAIN_PLANE_SIZE), 1.0f);
		planeWorldMatrix *= XMMatrixRotationRollPitchYaw(XM_PI / 2, 0.0f, 0.0f);
		
		XMINT2 tessellationFactors = {mountainTessellationFactors[0], mountainTessellationFactors[1]};
		
		mountainPlane->sendData(renderer->getDeviceContext(), D3D11_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST);
		mountainShader->setShaderParameters(
			renderer->getDeviceContext(),
			planeWorldMatrix, viewMatrix, 
			projectionMatrix, tessellationFactors,
			textureMgr->getTexture(MOUNTAIN_TEXTURE_NAME), textureMgr->getTexture(MOUNTAIN_HEIGHT_MAP_NAME), camera->getPosition());
		mountainShader->render(renderer->getDeviceContext(), mountainPlane->getIndexCount());
	}
	
	// Render water
	{
		XMMATRIX waterWorldMatrix = renderer->getWorldMatrix();
		waterWorldMatrix *= XMMatrixScaling(static_cast<float>(WATER_PLANE_SIZE), static_cast<float>(WATER_PLANE_SIZE), 1.0f);
		waterWorldMatrix *= XMMatrixRotationRollPitchYaw(XM_PI / 2, 0.0f, 0.0f);
		
		XMINT2 tessellationFactors = {waterTessellationFactors[0], waterTessellationFactors[1]};
		
		waterPlane->sendData(renderer->getDeviceContext(), D3D_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST);
		waterShader->setShaderParameters
		(
			renderer->getDeviceContext(), waterWorldMatrix, viewMatrix, projectionMatrix, 
			tessellationFactors, textureMgr->getTexture(NOISE_TEXTURE_NAME), simulationTime 
		);
		waterShader->render(renderer->getDeviceContext(), waterPlane->getIndexCount());
	}
	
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
	ImGui::SetWindowPos({0, 0}, 0);
	ImGui::Text("FPS: %.2f", timer->getFPS());
	ImGui::Checkbox("Wireframe mode", &wireframeToggle);
	
	ImGui::Spacing();
	
	ImGui::SliderInt2("Mountain Tessellation", mountainTessellationFactors, 1, 64);
	ImGui::SliderInt2("Water Tessellation", waterTessellationFactors, 1, 64);

	// Render UI
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

App1::~App1()
{
	// Run base application deconstructor
	BaseApplication::~BaseApplication();
}

