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
	enum MOTH_STATE {
		MOVING,
		AIMING,
		FIRING,
		NUM_MOTH_STATES
	};

protected:
	Vertex m_localVerts[NUM_EMBERMOTH_VERTS];
	Vertex m_laserVerts[300];
	Rgba8 m_color = Rgba8(125, 0, 0, 255);

	float m_laserCooldownSeconds = 2.0f;
	float m_aimDurationSeconds = 1.0f;
	float m_laserFiringSeconds = 2.0f;
	
	MOTH_STATE m_mothState = MOVING;
};