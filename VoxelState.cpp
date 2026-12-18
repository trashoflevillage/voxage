#pragma once
#include "VoxelState.h"

std::unordered_map<std::string, VoxelState> gVoxelStateRegistry = std::unordered_map<std::string, VoxelState>();
std::unordered_map<std::string, Model> gVoxelStateModelRegistry = std::unordered_map<std::string, Model>();
std::unordered_map<std::string, Texture> gVoxelStateTextureRegistry = std::unordered_map<std::string, Texture>();

void VoxelState::Register(std::string id, VoxelState state) {
	auto it = state.mValues.find("model");
	if (it != state.mValues.end()) { // checks if the iterator ends before finding model, meaning model does not exist
		if (it->second.type() == typeid(std::string)) {
			std::string modelName = std::any_cast<std::string>(state.mValues.at("model"));
			std::string modelPath = "assets/models/" + modelName + ".obj";
			if (!gVoxelStateModelRegistry.contains(modelName)) gVoxelStateModelRegistry[modelName] = LoadModel(modelPath.c_str());
		}
	}

	it = state.mValues.find("texture");
	if (it != state.mValues.end()) { // checks if the iterator ends before finding model, meaning model does not exist
		if (it->second.type() == typeid(std::string)) {
			std::string textureName = std::any_cast<std::string>(state.mValues.at("texture"));
			std::string texturePath = "assets/textures/" + textureName + ".png";
			if (!gVoxelStateTextureRegistry.contains(textureName)) gVoxelStateTextureRegistry[textureName] = LoadTexture(texturePath.c_str());
		}
	}

	gVoxelStateRegistry[id] = state;
}

void VoxelState::RegisterVoxelStates() {
	Register("empty", VoxelState());
	VoxelState dirt = VoxelState();
	dirt.mValues["model"] = std::string("cube");
	dirt.mValues["texture"] = std::string("dirt");
	Register("dirt", dirt);
}

VoxelState* VoxelState::Get(std::string id)
{
	return &gVoxelStateRegistry.at(id);
}

Model* VoxelState::GetModel() {
	auto it = mValues.find("model");
	if (it != mValues.end()) { // checks if the iterator ends before finding model, meaning model does not exist
		if (it->second.type() == typeid(std::string)) {
			std::string modelName = std::any_cast<std::string>(mValues.at("model"));
			if (!gVoxelStateModelRegistry.contains(modelName)) return nullptr;
			else return &gVoxelStateModelRegistry[modelName];
		}
	}
	return nullptr;
}

Texture2D* VoxelState::GetTexture() {
	auto it = mValues.find("texture");
	if (it != mValues.end()) { // checks if the iterator ends before finding model, meaning model does not exist
		if (it->second.type() == typeid(std::string)) {
			std::string textureName = std::any_cast<std::string>(mValues.at("texture"));
			if (!gVoxelStateTextureRegistry.contains(textureName)) return nullptr;
			else return &gVoxelStateTextureRegistry[textureName];
		}
	}
	return nullptr;
}