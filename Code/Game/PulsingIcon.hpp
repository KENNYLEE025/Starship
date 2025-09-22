#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Rgba8.hpp"
class PulsingIcon
{
public:
	Vertex m_localVerts[3];
	Rgba8 m_playColor;

public:
	PulsingIcon();
	~PulsingIcon();

	void UpdatePulse();

private:
	void InitializeLocalPulsingIconVerts();
};