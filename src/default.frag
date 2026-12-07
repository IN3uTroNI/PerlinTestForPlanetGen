/*
#version 330 core
in vec3 color;
out vec4 FragColor;
void main()
{
	FragColor = vec4(color, 1.0);
}
*/

#version 330 core
in vec3 color;
in float waterMask;
in float depth;

out vec4 FragColor;

uniform float time;

void main()
{
	vec3 finalColor = color;

	if (waterMask > 0.0)
	{
		// light blue near the shore, darker blue in deep water
		vec3 shallow = vec3(0.55, 0.85, 0.95);
		vec3 deep    = vec3(0.10, 0.30, 0.70);
		vec3 water   = mix(shallow, deep, smoothstep(0.0, 0.8, depth));

		// soft bands that follow the coastline and move toward the shore
		float wave = sin(depth * 25.0 + time * 1.5) * 0.5 + 0.5;
		water += wave * 0.06;

		finalColor = mix(color, water, waterMask);
	}

	FragColor = vec4(finalColor, 1.0);
}