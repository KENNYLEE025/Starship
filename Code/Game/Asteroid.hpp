#pragma once
#include "Game/Entity.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Engine.hpp"
#include "Game/App.hpp"
#include "Engine/Math/MathUtils.hpp"


constexpr int NUM_ASTEROID_SIDES = 16;						// How many sides (triangles) the asteroid has
constexpr int NUM_ASTEROID_TRIS = NUM_ASTEROID_SIDES;
constexpr int NUM_ASTEROID_VERTS = NUM_ASTEROID_TRIS * 3;

class Asteroid : public Entity
{
public:
	Asteroid(Game* owner, Vec2 const& startPos);
	~Asteroid();

	virtual void Die() override;
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;

	void TakeDamage(int m_damage);

public:
	int m_health = 3;

protected:
	Rgba8 m_color = Rgba8(100, 100, 100, 255);

private:
	void InitializeLocalVerts();
	void WrapPositionWithinScreen(Vec2& position);

private:
	Vertex m_localVerts[NUM_ASTEROID_VERTS];
	
	
};