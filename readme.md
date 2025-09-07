2a: Fully complete readme file

3c: Check render() functions to ensure that they are const methods
	(not changing game state)
3d,3e: Complete DebugDraw() functions

4f,4g,4h,4i: Create all engine subsystems and call startups for them


5c: Ensure that all OpenGL functions are called within Renderer.cpp only
5d: Make sure that we only use <gl/gl.h> for Renderer.cpp.
5e: Ensure that #pragma comment(lib, "opengl32.lib") is only in Renderer.cpp

5f - vii: Ensure that CreateRenderingContext is only called from Renderer.cpp
5f viii, ix: fill in function parameters

5f-xi - Ensure that DrawVertexArray is only called from Renderer.cpp and works as intended

Other miscellaneous notes:
Vertex_PCU may be analogous to Vertex as class
There may be aliases that are used for some classes portrayed in the video

ADDITIONAL NOTES
Optimize #include's to ensure that we are only including what we need
