#include "PlayerInputMapper.h"
PlayerCommand PlayerInputMapper::Make(const Input& input, float dt)const {

	Vector3 move(
		float(input.GetKey('D')) - float(input.GetKey('A')),
		0.0f,
		float(input.GetKey('W')) - float(input.GetKey('S'))
	);

	Vector3 aim(
		float(input.GetMouseDeltaY()*0.001f),
		float(input.GetMouseDeltaX()*0.001f),
		0.0f
		);

	bool dodge = false;
	bool attack = false;
	bool collect = false;
	bool heal = false;

	// 左クリックで近接攻撃
	if (input.GetMouseButton(0)) { attack = true; }
	// 右クリックで死体回収・玉作成
	if (input.GetMouseButton(1)) { collect = true; }
	// Spaceキーで回避
	if (input.GetKeyDown(VK_SPACE)) { dodge = true; }
	// EキーでHP回復
	if (input.GetKeyDown('E')) { heal = true; }

	if (input.IsPadConnected()) {

		Vector3 padMove(input.GetLeftStickX(), 0.0f, input.GetLeftStickY());
		Vector3 padAim(-input.GetRightStickY(),input.GetRightStickX(), 0.0f);

		if (padMove.Length() > 0.0f) { move = padMove; }
		if (padAim.Length() > 0.0f) { aim = padAim*mPadLookSpeed * dt; }
		if (input.GetPadButtonDown(XINPUT_GAMEPAD_A)) { dodge = true; }
		if (input.GetPadButtonDown(XINPUT_GAMEPAD_RIGHT_SHOULDER)) { attack = true; }
		if (input.GetPadButtonDown(XINPUT_GAMEPAD_LEFT_SHOULDER)) { collect = true; }
		if (input.GetPadButtonDown(XINPUT_GAMEPAD_X)) { heal = true; }
	}

	PlayerCommand cmd;
	// 斜め入力で長さ√2 にならないよう、1を超えたら1にそろえる
	cmd.move = (move.Length() > 1.0f) ? move.Normalized() : move;
	cmd.aim = aim;
	cmd.isDodge = dodge;
	cmd.isAttack = attack;
	cmd.isCollect = collect;
	cmd.isHeal = heal;
	return cmd;

}