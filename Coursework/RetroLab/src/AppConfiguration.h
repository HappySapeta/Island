#pragma once

constexpr int SCREEN_WIDTH = 2560;
constexpr int SCREEN_HEIGHT = 1600;
constexpr bool ENABLE_FULLSCREEN = true;

static const wchar_t* MOUNTAIN_TEXTURE_NAME = L"mountain";
static const wchar_t* MOUNTAIN_TEXTURE_PATH = L"res/mountain.png";
static const wchar_t* MOUNTAIN_HEIGHT_MAP_NAME = L"heightMap";
static const wchar_t* MOUNTAIN_HEIGHT_MAP_PATH = L"res/heightMap.png";

static const wchar_t* BASIC_VERTEX_SHADER_NAME = L"basic_vs.cso";
static const wchar_t* BASIC_PIXEL_SHADER_NAME = L"basic_ps.cso";

static const wchar_t* MOUNTAIN_HULL_SHADER_NAME = L"mountain_hs.cso";
static const wchar_t* MOUNTAIN_DOMAIN_SHADER_NAME = L"mountain_ds.cso";
static const wchar_t* MOUNTAIN_PIXEL_SHADER_NAME = L"mountain_ps.cso";

static const wchar_t* MOUNTAIN_DEPTH_HULL_SHADER_NAME = L"mountain_depth_hs.cso";
static const wchar_t* MOUNTAIN_DEPTH_DOMAIN_SHADER_NAME = L"mountain_depth_ds.cso";

static const wchar_t* WATER_HULL_SHADER_NAME = L"water_hs.cso";
static const wchar_t* WATER_DOMAIN_SHADER_NAME = L"water_ds.cso";
static const wchar_t* WATER_PIXEL_SHADER_NAME = L"water_ps.cso";

static const wchar_t* SKYBOX_TEXTURE_NAME = L"skybox";
static const wchar_t* SKYBOX_TEXTURE_PATH = L"res/skybox.dds";
static const wchar_t* SKYBOX_VERTEX_SHADER_NAME = L"skybox_vs.cso";
static const wchar_t* SKYBOX_PIXEL_SHADER_NAME = L"skybox_ps.cso";

static const wchar_t* SCREEN_VERTEX_SHADER_NAME = L"screen_vs.cso";
static const wchar_t* SCREEN_PIXEL_SHADER_NAME = L"screen_ps.cso";

constexpr int MOUNTAIN_PLANE_SIZE = 100;
constexpr int MOUNTAIN_RESOLUTION = 20;
constexpr int WATER_PLANE_SIZE = 200;
constexpr int WATER_RESOLUITON = 20;
constexpr float SIM_SPEED = 0.01f;

// Update constant in the shaders.
constexpr int NUM_WAVES = 64;