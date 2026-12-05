#include "FollowCamera.h"
#include <cmath>
#include <iostream>

void FollowCamera::Initialize(Vector3 targetPosition) {


	mNow.pos = targetPosition + mOffset.pos;
	mNow.rotate = {};
}

Vector3 FollowCamera::UpdatePos(
	Vector3 targetPosition
) {
	Vector3 pos;
	Vector3 desiredPosition;
	desiredPosition = targetPosition + mOffset.pos;
	targetPosition.y = targetPosition.y + 1;
	mNow.pos.y = mNow.pos.y;

	targetPosition.x = targetPosition.x - (std::sin(mYaw) * std::cos(mPitch)) * mDistance;
	targetPosition.y = targetPosition.y + std::sin(mPitch) * mDistance;
	targetPosition.z = targetPosition.z - (cos(mYaw) * cos(mPitch)) * mDistance;

	//yawとpitchを使い、プレイヤーの周辺を回るカメラを作成
	pos.x = std::lerp(mNow.pos.x, targetPosition.x, kInterpolationRate);
	pos.y = std::lerp(mNow.pos.y, targetPosition.y, kInterpolationRate);
	pos.z = std::lerp(mNow.pos.z, targetPosition.z, kInterpolationRate);

	//pos.x = targetPosition.x;
	//pos.y = targetPosition.y;
	//pos.z = targetPosition.z;

	mNow.pos = pos;
	return pos;
}

Vector3 FollowCamera::UpdateRotate(
	Vector3 rotate
) {

	mPitch += rotate.x;
	mYaw += rotate.y;

	if (mPitch <= -0.02f) {
		mPitch = -0.02f;
	}
	else if (mPitch >= 0.6f) {
		mPitch = 0.6f;
	}

	return Vector3{ mPitch, mYaw,0.0f };
}