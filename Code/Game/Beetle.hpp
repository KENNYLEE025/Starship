#pragma once
#include "Game/Entity.hpp"
#include "Engine/Core/VertexUtils.hpp"

constexpr int NUM_BEETLE_TRIS = 3;
constexpr int NUM_BEETLE_VERTS = NUM_BEETLE_TRIS * 3;	

class Beetle : public Entity
{
public:
	Beetle(Game* owner, Vec2 const& startPos);
	~Beetle();

	virtual void Die() override { m_isDead = true; m_isGarbage = true; };
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;

	void TakeDamage(int m_damage);
public:
	int m_health = 3;
	

private:
	void InitializeLocalVerts();

protected:
	Vertex m_localVerts[NUM_BEETLE_VERTS];

	bool m_isTurningLeft = false;
	bool m_isTurningRight = false;
	bool m_isThrusting = false;
};