#pragma once
#include "World.h"
#include "raylib.h"

World::World() {
}

void World::DrawWorld() {
	DrawGrid(20, 1.0f);
	for (Chunk c : mLoadedChunks) {
		c.DrawChunk();
	}
}

/// <summary>
/// Loads a chunk at the provided chunk position.
/// </summary>
/// <param name="chunkX"></param>
/// <param name="chunkY"></param>
/// <param name="chunkZ"></param>
/// <returns></returns>
Chunk* World::LoadChunk(int chunkX, int chunkY, int chunkZ) {
	Chunk chunk = Chunk();
	for (int x = 0; x < CHUNK_SIZE; x++)
		for (int y = 0; y < CHUNK_SIZE; y++)
			for (int z = 0; z < CHUNK_SIZE; z++)
				chunk.mVoxelStates[x][y][z] = VoxelState::Get("empty");
	chunk.mChunkX = chunkX;
	chunk.mChunkY = chunkY;
	chunk.mChunkZ = chunkZ;
	chunk.mWorld = this;
	mLoadedChunks.push_back(chunk);
	return &mLoadedChunks.back();
}

void World::SetVoxel(VoxelState* state, int x, int y, int z) {
	int chunkX = x, chunkY = y, chunkZ = z;
	VoxelPosToChunkPos(chunkX, chunkY, chunkZ);
	x -= chunkX * CHUNK_SIZE;
	y -= chunkY * CHUNK_SIZE;
	z -= chunkZ * CHUNK_SIZE;
	Chunk* chunk;
	if (!IsChunkLoaded(chunkX, chunkY, chunkZ)) chunk = LoadChunk(chunkX, chunkY, chunkZ);
	else chunk = FindLoadedChunkAtPos(chunkX, chunkY, chunkZ);
	chunk->mVoxelStates[x][y][z] = state;
}

/// <summary>
/// Unloads a chunk at the provided chunk position.
/// </summary>
/// <param name="chunkX"></param>
/// <param name="chunkY"></param>
/// <param name="chunkZ"></param>
void World::UnloadChunk(int chunkX, int chunkY, int chunkZ) {
	for (int i = 0; i < mLoadedChunks.size(); i++) {
		Chunk c = mLoadedChunks.at(i);
		if (c.mChunkX == chunkX && c.mChunkY == chunkY && c.mChunkZ == chunkZ) {
			mLoadedChunks.erase(mLoadedChunks.begin() + i);
		}
	}
}

/// <summary>
/// Converts a voxel position to a chunk position.
/// </summary>
/// <param name="x"></param>
/// <param name="y"></param>
/// <param name="z"></param>
void World::VoxelPosToChunkPos(int& x, int& y, int& z) {
	float newX = (float)x / CHUNK_SIZE;
	float newY = (float)y / CHUNK_SIZE;
	float newZ = (float)z / CHUNK_SIZE;
	x = floor(newX);
	y = floor(newY);
	z = floor(newZ);
}

/// <summary>
/// Converts a chunk position to a voxel position.
/// </summary>
/// <param name="x"></param>
/// <param name="y"></param>
/// <param name="z"></param>
void World::ChunkPosToVoxelPos(int& x, int& y, int& z) {
	x *= CHUNK_SIZE;
	y *= CHUNK_SIZE;
	z *= CHUNK_SIZE;
}

/// <summary>
/// Converts a world position to a voxel position.
/// </summary>
/// <param name="x"></param>
/// <param name="y"></param>
/// <param name="z"></param>
void World::WorldPosToVoxelPos(int& x, int& y, int& z) {
	floor(x);
	floor(y);
	floor(z);
}

bool World::IsChunkLoaded(int chunkX, int chunkY, int chunkZ) {
	Chunk* chunk = FindLoadedChunkAtPos(chunkX, chunkY, chunkZ);
	return chunk != nullptr;
}

Chunk* World::FindLoadedChunkAtPos(int chunkX, int chunkY, int chunkZ) {
	for (Chunk& c : mLoadedChunks) {
		if (c.mChunkX == chunkX && c.mChunkY == chunkY && c.mChunkZ == chunkZ) {
			return &c;
		}
	}
	return nullptr;
}