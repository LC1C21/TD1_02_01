#pragma once
#include "Vector2.h"

class Energy
{
public:
	Energy();
	void Update();
	void Draw();
	bool CanUse(float amount) const;
	void Consume(float amount);
private:
	Vector2 position_;
	Vector2 size_;
	float InitialValueEnergy_;//初期値
	float CurrentValueEnergy_;//現在値
	float MaximumValueEnergy_;//最大値
	float BaseAdditiveValue_;//基礎加算値
	float energyRate_;
	unsigned int gaugeColor_;
	unsigned int gaugeBackGroundColor_;
};
