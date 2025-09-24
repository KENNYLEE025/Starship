#include "Game/PulsingIcon.hpp"

PulsingIcon::PulsingIcon()
{
	m_playColor = Rgba8(0, 255, 0, 255);
	InitializeLocalPulsingIconVerts(m_localVerts);
}

PulsingIcon::~PulsingIcon()
{

}

void PulsingIcon::InitializeLocalPulsingIconVerts(Vertex* vertexArray)
{
	vertexArray[0].m_position = Vec3(9.f, 4.f, 0.f);
	vertexArray[1].m_position = Vec3(11.f, 5.f, 0.f);
	vertexArray[2].m_position = Vec3(9.f, 6.f, 0.f);

	vertexArray[0].m_color = m_playColor;
	vertexArray[1].m_color = m_playColor;
	vertexArray[2].m_color = m_playColor;
}

void PulsingIcon::UpdatePulse()
{
	if (m_localVerts->m_color.g >= 255)
	{
		m_localVerts->m_color.g -= static_cast<unsigned char>(10);
	}
	else if (m_localVerts->m_color.g <= 127)
	{
		m_localVerts->m_color.g += static_cast<unsigned char>(10);
	}
}

