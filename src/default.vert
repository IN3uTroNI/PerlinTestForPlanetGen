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
	waterMask = smoothstep(0.0, 0.01, aDepth);   // any palette, no color test
	depth = aDepth;
	objPos = aPos;
	color = aColor;
	gl_Position = mvp * vec4(aPos, 1.0);
}