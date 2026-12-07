#pragma once
#include "../../ShizukuEngine/Engine/Math/Vector3.h"
#include "../../ShizukuEngine/Engine/Math/Vector.h"

struct PlayerCommand
{
	Vector3 move{};
	Vector3 aim{};
	bool isFire = false;
	bool isDodge = false;
	bool isAttack = false;
	bool isCollect = false;
	bool isHeal = false;
};


