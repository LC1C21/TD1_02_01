#pragma once
#include "Vector2.h"
#include "Player.h"

class PlayerHp
{
public:
	PlayerHp();
	void Update(const char keys[256], const char preKeys[256]);
	void Draw();
	bool IsDead() const;
private:
	Vector2 position_;
	Vector2 size_;
	float hpRate_;
	unsigned int gaugeColor_;
	unsigned int gaugeBackGroundColor_;
};