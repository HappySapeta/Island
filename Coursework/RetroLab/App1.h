// Application.h
#ifndef _APP1_H
#define _APP1_H

// Includes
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
	
	float simTime = 0.0f;
};

#endif