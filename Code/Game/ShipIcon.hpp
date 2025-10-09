#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Vertex.hpp"

constexpr int NUM_SHIP_ICON_TRIS = 5;
constexpr int NUM_SHIP_ICON_VERTS = NUM_SHIP_ICON_TRIS * 3;

class ShipIcon
{
public:
	Vertex m_localVerts[NUM_SHIP_ICON_VERTS];

public:
	ShipIcon();
	~ShipIcon();

	void UpdateMovement();

private:
	void InitializeLocalIconVerts(Vertex* m_localVerts);
};