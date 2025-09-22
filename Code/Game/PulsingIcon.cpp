#include "Game/PulsingIcon.hpp"

PulsingIcon::PulsingIcon()
{
	m_playColor = Rgba8(0, 255, 0, 255);
	InitializeLocalPulsingIconVerts();
}

PulsingIcon::~PulsingIcon()
{

}

void PulsingIcon::InitializeLocalPulsingIconVerts()
{
	m_localVerts[0].m_position = Vec3(-1.f, -1.f, 0.f);
	m_localVerts[1].m_position = Vec3(0.f, 1.f, 0.f);
	m_localVerts[2].m_position = Vec3(-1.f, 1.f, 0.f);

	m_localVerts[0].m_color = m_playColor;
	m_localVerts[1].m_color = m_playColor;
	m_localVerts[2].m_color = m_playColor;
}

void PulsingIcon::UpdatePulse()
{
	if (m_playColor.g >= 255)
	{
		m_playColor.g += static_cast<unsigned char>(-3);
	}
	else if (m_playColor.g <= 127)
	{
		m_playColor.g += 3;
	}
}

