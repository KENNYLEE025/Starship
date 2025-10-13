#pragma once

#include "Game/Entity.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/AABB2.hpp"
//TODO Add verts and tris customization for Embermoth
constexpr int NUM_EMBERMOTH_TRIS = 10;
constexpr int NUM_EMBERMOTH_VERTS = NUM_EMBERMOTH_TRIS * 3;
constexpr int NUM_LASER_TRIS = 2;
constexpr int NUM_LASER_VERTS = NUM_LASER_TRIS * 3;

class Embermoth : public Entity
{
public:
	Embermoth(Game* owner, Vec2 const& startPos);
	~Embermoth();

	virtual void Die() override;
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;

	void DrawLaserLine(Vec2 const& embermothPos, Vec2 const& playerShipPos, float thickness);

public:
	bool m_isLaserFired = false;
	AABB2 m_laserHitbox;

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
	Vertex m_laserVerts[NUM_LASER_VERTS];
	Rgba8 m_color = Rgba8(125, 0, 0, 255);

	float m_laserCooldownSeconds = EMBERMOTH_FIRE_COOLDOWN_SECONDS;
	float m_aimDurationSeconds = EMBERMOTH_LASER_WARMUP_SECONDS;
	float m_laserFiringSeconds = EMBERMOTH_FIRING_DURATION_SECONDS;

	Vec2 m_lockedAimPosition;	
	

	MOTH_STATE m_mothState = MOVING;
};