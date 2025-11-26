#include "App1.h"

constexpr float PLANE_RESOLUTION = 10;
constexpr float PLANE_SCALE_FACTOR = 100 / PLANE_RESOLUTION; 

void App1::init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input *in, bool VSYNC, bool FULL_SCREEN)
{
	// Call super/parent init function (required!)
	BaseApplication::init(hinstance, hwnd, screenWidth, screenHeight, in, VSYNC, FULL_SCREEN);
	
	planeMesh = std::make_unique<PlaneMesh>(renderer->getDevice(), renderer->getDeviceContext(), PLANE_RESOLUTION);
	shader = std::make_unique<SimpleShader>(renderer->getDevice(), hwnd, L"basic_vs.cso", L"basic_ps.cso");
	
	camera->setPosition(100.0f, 50.0f, 0.0f);
	camera->setRotation(45.0f, -45.0f, 0.0f);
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
		planeWorldMatrix *= XMMatrixScaling(PLANE_SCALE_FACTOR, PLANE_SCALE_FACTOR, PLANE_SCALE_FACTOR);
		
		planeMesh->sendData(renderer->getDeviceContext());
		shader->setShaderParameters(renderer->getDeviceContext(), planeWorldMatrix, viewMatrix, projectionMatrix);
		shader->render(renderer->getDeviceContext(), planeMesh->getIndexCount());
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
	ImGui::SetWindowSize({200, 75});
	ImGui::SetWindowPos({0, 0}, 0);
	ImGui::Text("FPS: %.2f", timer->getFPS());
	ImGui::Checkbox("Wireframe mode", &wireframeToggle);

	// Render UI
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

App1::~App1()
{
	// Run base application deconstructor
	BaseApplication::~BaseApplication();
}

