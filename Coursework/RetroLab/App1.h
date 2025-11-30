// Application.h
#ifndef _APP1_H
#define _APP1_H

// Includes
#include <array>

#include "DXF.h"
#include "src/SimpleShader.h"
#include "src/QuadTessellationMesh.h"

class App1 : public BaseApplication
{
public:

	~App1();
	void init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input* in, bool VSYNC, bool FULL_SCREEN);
	bool frame();

protected:
	
	bool render();
	void gui();
	
private:
	
	std::unique_ptr<QuadTessellationMesh> tessPlane;
	std::unique_ptr<SimpleShader> shader;
	
	//int planeSize = 1;
	std::array<int, 2> tessellationFactors = {1, 1};

};

#endif