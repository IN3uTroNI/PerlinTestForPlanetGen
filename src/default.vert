/*
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 color;

uniform mat4 mvp;

void main()
{
	gl_Position = mvp * vec4(aPos, 1.0);
	color = aColor;
}
*/

#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in float aDepth;

out vec3 color;
out float waterMask;
out float depth;
out vec3 objPos;

uniform mat4 mvp;

void main()
{
	waterMask = smoothstep(0.1, 0.4, aColor.b - max(aColor.r, aColor.g));
	depth = aDepth;
	objPos = aPos;
	color = aColor;
	gl_Position = mvp * vec4(aPos, 1.0);
}