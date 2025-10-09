#include "Game/ShipIcon.hpp"

//-------------------------------------------------------------------------
ShipIcon::ShipIcon()
{
	InitializeLocalIconVerts(m_localVerts);
}

//-------------------------------------------------------------------------
ShipIcon::~ShipIcon()
{

}



//-------------------------------------------------------------------------
void ShipIcon::UpdateMovement()
{

}

void ShipIcon::InitializeLocalIconVerts(Vertex* vertexArray)
{
	// Nose of Ship: D
	vertexArray[0].m_position = Vec3(1.f, 0.f, 0.f);
	vertexArray[1].m_position = Vec3(0.f, 1.f, 0.f);
	vertexArray[2].m_position = Vec3(0.f, -1.f, 0.f);

	// Left Wing of Ship: A
	vertexArray[3].m_position = Vec3(2.0f, 1.0f, 0.0f);
	vertexArray[4].m_position = Vec3(0.0f, 2.0f, 0.0f);
	vertexArray[5].m_position = Vec3(-2.0f, 1.0f, 0.0f);

	// Right Wing of Ship: E
	vertexArray[6].m_position = Vec3(2.0f, -1.0f, 0.0f);
	vertexArray[7].m_position = Vec3(-2.0f, -1.0f, 0.0f);
	vertexArray[8].m_position = Vec3(0.0f, -2.0f, 0.0f);

	// Body (quad-tri 1 of 2): C
	vertexArray[9].m_position = Vec3(0.0f, 1.0f, 0.0f);
	vertexArray[10].m_position = Vec3(-2.0f, -1.f, 0.f);
	vertexArray[11].m_position = Vec3(0.0f, -1.f, 0.0f);

	// Body (quad-tri 2 of 2): B
	vertexArray[12].m_position = Vec3(0.0f, 1.0f, 0.0f);
	vertexArray[13].m_position = Vec3(-2.0f, 1.0f, 0.0f);
	vertexArray[14].m_position = Vec3(-2.0f, -1.f, 0.f);

	for (int vertIndex = 0; vertIndex < NUM_SHIP_ICON_VERTS; vertIndex++)
	{
		vertexArray[vertIndex].m_color = Rgba8(102, 153, 204, 255);
	}
}
