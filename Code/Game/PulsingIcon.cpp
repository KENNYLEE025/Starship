#include "Game/PulsingIcon.hpp"

//-------------------------------------------------------------------------
PulsingIcon::PulsingIcon()
{
	m_playColor = Rgba8(0, 255, 0, 255);
	InitializeLocalPulsingIconVerts(m_localVerts);
	m_isColorFading = true;
}

//-------------------------------------------------------------------------
PulsingIcon::~PulsingIcon()
{

}

//-------------------------------------------------------------------------
void PulsingIcon::InitializeLocalPulsingIconVerts(Vertex* vertexArray)
{
	vertexArray[0].m_position = Vec3(720.f, 320.f, 0.f);
	vertexArray[1].m_position = Vec3(880.f, 400.f, 0.f);
	vertexArray[2].m_position = Vec3(720.f, 480.f, 0.f);

	vertexArray[0].m_color = m_playColor;
	vertexArray[1].m_color = m_playColor;
	vertexArray[2].m_color = m_playColor;
}

//-------------------------------------------------------------------------
void PulsingIcon::UpdatePulse()
{
	if (m_localVerts->m_color.g <= 255 && m_localVerts->m_color.g > 125 && m_isColorFading)
	{
		m_localVerts[0].m_color.g -= static_cast<unsigned char>(1);
		m_localVerts[1].m_color.g -= static_cast<unsigned char>(1);
		m_localVerts[2].m_color.g -= static_cast<unsigned char>(1);
		if (m_localVerts[0].m_color.g < 127 && m_isColorFading)
		{
			m_isColorFading = false;
		}
	}
	else if (!m_isColorFading)
	{
		m_localVerts[0].m_color.g += static_cast<unsigned char>(1);
		m_localVerts[1].m_color.g += static_cast<unsigned char>(1);
		m_localVerts[2].m_color.g += static_cast<unsigned char>(1);
		if (m_localVerts[0].m_color.g >= 255 && !m_isColorFading)
		{
			m_isColorFading = true;
		}
	}
}