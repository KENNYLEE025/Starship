#pragma once
#include "Game/Entity.hpp"
#include "Engine/Core/VertexUtils.hpp"

//-------------------------------------------------------------------------
constexpr int NUM_BEETLE_TRIS = 14;
constexpr int NUM_BEETLE_VERTS = NUM_BEETLE_TRIS * 3;	

//-------------------------------------------------------------------------
class Beetle : public Entity
{
public:
	Beetle(Game* owner, Vec2 const& startPos);
	~Beetle();

	virtual void Die() override;
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;

private:
	void		InitializeLocalVerts();

protected:
	Vertex		m_localVerts[NUM_BEETLE_VERTS];
	Rgba8		m_color = Rgba8(0, 125, 0, 255);
};