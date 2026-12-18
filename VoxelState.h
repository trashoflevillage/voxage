#pragma once
#include <unordered_map>
#include <string>
#include <any>
#include "json.h"
#include <raylib.h>

class VoxelState
{
public:
	static void Register(std::string id, VoxelState state);
	static void RegisterVoxelStates();
	static VoxelState* Get(std::string id);
	Model* GetModel();
	Texture2D* GetTexture();
	std::unordered_map<std::string, std::any> mValues;
};

extern std::unordered_map<std::string, VoxelState> gVoxelStateRegistry;