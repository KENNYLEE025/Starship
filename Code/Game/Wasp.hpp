#pragma once

#include "Game/Entity.hpp"
#include "Engine/Core/VertexUtils.hpp"

//-------------------------------------------------------------------------
constexpr int NUM_WASP_TRIS = 10;
constexpr int NUM_WASP_VERTS = NUM_WASP_TRIS * 3;

//-------------------------------------------------------------------------
class Wasp : public Entity
{
public:
	Wasp(Game* owner, Vec2 const& startPos);
	~Wasp();

	virtual void Die() override;
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;

private:
	void		 InitializeLocalVerts();

protected:
	Vertex		 m_localVerts[NUM_WASP_VERTS];
	Rgba8		 m_color = Rgba8(255, 255, 0, 255);
};