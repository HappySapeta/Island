#include "App1.h"

const wchar_t* MOUNTAIN_TEXTURE_NAME = L"mountain";
const wchar_t* MOUNTAIN_TEXTURE_PATH = L"res/mountain.png";

const wchar_t* MOUNTAIN_HEIGHT_MAP_NAME = L"heightMap";
const wchar_t* MOUNTAIN_HEIGHT_MAP_PATH = L"res/heightMap.png";

constexpr int PLANE_SIZE_CONST = 10;
constexpr uint32_t PLANE_RESOLUTION = 2;

void App1::init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input *in, bool VSYNC, bool FULL_SCREEN)
{
	// Call super/parent init function (required!)
	BaseApplication::init(hinstance, hwnd, screenWidth, screenHeight, in, VSYNC, FULL_SCREEN);
	
	textureMgr->loadTexture(MOUNTAIN_TEXTURE_NAME, MOUNTAIN_TEXTURE_PATH);
	textureMgr->loadTexture(MOUNTAIN_HEIGHT_MAP_NAME, MOUNTAIN_HEIGHT_MAP_PATH);
	tessPlane = std::make_unique<QuadTessellationMesh>(renderer->getDevice(), renderer->getDeviceContext(), PLANE_RESOLUTION);
	shader = std::make_unique<SimpleShader>(renderer->getDevice(), hwnd, L"basic_vs.cso", L"basic_ps.cso", L"tess_hs.cso", L"tess_ds.cso");
	
	camera->setPosition(0.0f, 10.0f, -10.0f);
	camera->setRotation(45.0f, 0.0f, 0.0f);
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

	// Render plane
	{
		XMMATRIX planeWorldMatrix = renderer->getWorldMatrix();
		planeWorldMatrix *= XMMatrixScaling(static_cast<float>(planeSize), static_cast<float>(planeSize), 1.0f);
		planeWorldMatrix *= XMMatrixRotationRollPitchYaw(XM_PI / 2, 0.0f, 0.0f);
		 
		tessPlane->sendData(renderer->getDeviceContext(), D3D11_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST);
		
		const XMINT2 tessFactors = {tessellationFactors[0], tessellationFactors[1]};
		shader->setShaderParameters(renderer->getDeviceContext(), 
			planeWorldMatrix, viewMatrix, 
			projectionMatrix, tessFactors,
			textureMgr->getTexture(MOUNTAIN_TEXTURE_NAME), textureMgr->getTexture(MOUNTAIN_HEIGHT_MAP_NAME));
		shader->render(renderer->getDeviceContext(), tessPlane->getIndexCount());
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
	ImGui::SetWindowSize({450, 125});
	ImGui::SetWindowPos({0, 0}, 0);
	ImGui::Text("FPS: %.2f", timer->getFPS());
	ImGui::Checkbox("Wireframe mode", &wireframeToggle);
	
	ImGui::Spacing();
	
	ImGui::SliderInt("Plane Size", &planeSize, 1, 10);
	ImGui::SliderInt2("Tessellation Factors", tessellationFactors.data(), 1, 64);	

	// Render UI
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

App1::~App1()
{
	// Run base application deconstructor
	BaseApplication::~BaseApplication();
}

