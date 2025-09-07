// USE VIDEO 03: 11:51

#pragma once
#include "Game/Entity.hpp"
// TODO: VERTEX_PCU.hpp OR VERTEX.hpp
//#include "Engine/Core/Vertex_PCU.hpp"

constexpr int NUM_ASTEROID_SIDES = 16;
constexpr int NUM_ASTEROID_TRIS = NUM_ASTEROID_SIDES;
constexpr int NUM_ASTEROID_VERTS = NUM_ASTEROID_TRIS * 3;

class Android : public Entity
{
public:
	//TODO: UNCOMMENT AFTER REFACTORING
	//Asteroid(Game* owner, Vec2 const& startPos);
	//~Asteroid();

	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;

private:
	void InitializeLocalVerts();

private:
	
	// TODO: VERTEX_PCU.hpp OR VERTEX.hpp
	//Vertex_PCU m_localVerts[NUM_ASTEROID_VERTS];
};