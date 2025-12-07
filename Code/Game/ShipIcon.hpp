#pragma once

#include "Engine/Core/Vertex.hpp"

//-------------------------------------------------------------------------
enum ShipFacingDirection
{
	WEST,
	EAST,
	NUM_DIRECTIONS
};

//-------------------------------------------------------------------------
constexpr int NUM_SHIP_ICON_TRIS = 5;
constexpr int NUM_SHIP_ICON_VERTS = NUM_SHIP_ICON_TRIS * 3;

//-------------------------------------------------------------------------
class ShipIcon
{
public:
	Vertex m_localVerts[NUM_SHIP_ICON_VERTS];
	bool m_switchForwardVelocity = false;
	float m_orientationDegrees = 0.0f;
	float m_orientationScale = 30.f;

public:
	ShipIcon();
	~ShipIcon();

private:
	void InitializeLocalIconVerts(Vertex* m_localVerts);
};