#pragma once

#include "Game/Entity.hpp"
#include "Engine/Core/VertexUtils.hpp"
//TODO Add verts and tris customization for Embermoth
constexpr int NUM_EMBERMOTH_TRIS = 10;
constexpr int NUM_EMBERMOTH_VERTS = NUM_EMBERMOTH_TRIS * 3;

class Embermoth : public Entity
{
public:
	Embermoth(Game* owner, Vec2 const& startPos);
	~Embermoth();

	virtual void Die() override;
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;
private:
	void InitializeLocalVerts();

protected:
	Vertex m_localVerts[NUM_EMBERMOTH_VERTS];
	Rgba8 m_color = Rgba8(125, 0, 0, 255);
};