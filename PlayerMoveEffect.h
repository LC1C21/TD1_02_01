#pragma once
#include "Vector2.h"

struct Particle
{
	bool isActive;
	Vector2 position;
	Vector2 velocity;
	float radius;
};

struct Emitter
{
	Vector2 position;
	Vector2 size;
};

class MoveEffect
{
public:
	MoveEffect();
	void Emit(Vector2 position, Vector2 direction);
	void Update();
	void Draw();
private:
	static const int kParticleCount_ = 300;
	Particle particle_[kParticleCount_];
	Emitter emitter_;
	Vector2 particleAcceleration_;
	float particleSpeed_;
	float shrinkRate_;
};
