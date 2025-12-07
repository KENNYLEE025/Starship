#pragma once

#include "Game/App.hpp"
#include "Game/Entity.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Math/MathUtils.hpp"

//-------------------------------------------------------------------------
constexpr int NUM_ASTEROID_SIDES	= 16;						// How many sides (triangles) the asteroid has
constexpr int NUM_ASTEROID_TRIS		= NUM_ASTEROID_SIDES;
constexpr int NUM_ASTEROID_VERTS	= NUM_ASTEROID_TRIS * 3;

//-------------------------------------------------------------------------
class Asteroid : public Entity
{
public:
	Asteroid(Game* owner, Vec2 const& startPos);
	~Asteroid();

	virtual void Die() override;
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;

protected:
	Rgba8		 m_color = Rgba8(100, 100, 100, 255);

private:
	void		 InitializeLocalVerts();

private:
	Vertex		 m_localVerts[NUM_ASTEROID_VERTS];
};