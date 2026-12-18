#include "Player.h"
#include "raylib.h"

Player::Player() {
}

void Player::UpdatePlayer() {
	if (IsKeyDown(KEY_W)) mX += 0.1;
	if (IsKeyDown(KEY_S)) mX -= 0.1;
	if (IsKeyDown(KEY_A)) mZ -= 0.1;
	if (IsKeyDown(KEY_D)) mZ += 0.1;
	if (IsKeyDown(KEY_LEFT_SHIFT)) mY -= 0.1;
	if (IsKeyDown(KEY_SPACE)) mY += 0.1;


	if (IsKeyDown(KEY_E)) {
		int voxelX = mX, voxelY = mY, voxelZ = mZ;
		mWorld->WorldPosToVoxelPos(voxelX, voxelY, voxelZ);
		mWorld->SetVoxel(VoxelState::Get("dirt"), voxelX, voxelY, voxelZ);
	}

	if (IsKeyDown(KEY_R)) {
		int voxelX = mX, voxelY = mY, voxelZ = mZ;
		mWorld->WorldPosToVoxelPos(voxelX, voxelY, voxelZ);
		mWorld->SetVoxel(VoxelState::Get("empty"), voxelX, voxelY, voxelZ);
	}
}