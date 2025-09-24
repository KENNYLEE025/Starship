#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Rgba8.hpp"

constexpr int NUM_TRIS = 1;
constexpr int NUM_VERTS = NUM_TRIS * 3;
class PulsingIcon
{
public:
	Vertex m_localVerts[NUM_VERTS];
	Rgba8 m_playColor;
	bool m_isColorFading;

public:
	PulsingIcon();
	~PulsingIcon();

	void UpdatePulse();

private:
	void InitializeLocalPulsingIconVerts(Vertex* vertexArray);
};