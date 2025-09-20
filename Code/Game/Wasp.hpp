#pragma once
#include "Game/Entity.hpp"
#include "Engine/Core/VertexUtils.hpp"

constexpr int NUM_WASP_TRIS = 2;
constexpr int NUM_WASP_VERTS = NUM_WASP_TRIS * 3;

class Wasp : public Entity
{
public:
	Wasp(Game* owner, Vec2 const& startPos);
	~Wasp();

	virtual void Die() override { m_isDead = true; m_isGarbage = true; };
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;

	void TakeDamage(int damage);

public:
	int m_health = 2;

private:
	void InitializeLocalVerts();

protected:
	Vertex m_localVerts[NUM_WASP_VERTS];
};