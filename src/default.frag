#version 330 core
in vec3 color;
in float waterMask;
in float depth;

out vec4 FragColor;

uniform float time;

// ---- tweakables ----
const float SHALLOW_LIGHTEN = 0.20;  // was 0.35, lower so bright palettes (gold) don't wash out
const float DEEP_EXPONENT   = 1.8;   // replaces DEEP_DARKEN
const float DEEP_BRIGHTNESS = 0.9;
const float DEEP_RANGE      = 0.8;
const float WAVE_FREQ       = 25.0;
const float WAVE_SPEED      = 1.5;
const float WAVE_AMOUNT     = 0.12;  // now relative, not additive

vec3 waterGradient(vec3 base, float d)
{
	vec3 shallow = mix(base, vec3(1.0), SHALLOW_LIGHTEN);
	vec3 deep    = pow(base, vec3(DEEP_EXPONENT)) * DEEP_BRIGHTNESS;  // was base * (1.0 - DEEP_DARKEN)
	return mix(shallow, deep, smoothstep(0.0, DEEP_RANGE, d));
}

float waveBands(float d, float t)
{
	return sin(d * WAVE_FREQ + t * WAVE_SPEED) * 0.5 + 0.5;
}

void main()
{
	vec3 water = waterGradient(color, depth);
	water *= 1.0 + (waveBands(depth, time) - 0.5) * WAVE_AMOUNT;  // was water += ...

	vec3 finalColor = mix(color, clamp(water, 0.0, 1.0), waterMask);
	FragColor = vec4(finalColor, 1.0);
}