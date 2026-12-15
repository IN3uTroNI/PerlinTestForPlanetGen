//
// Created by neutron on 29.11.2026.
//

#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>
#include <glm/gtc/constants.hpp>
#include "headers/Perlin.h"
#include "headers/heightColors.h"


void CreatePerlin(PerlinConfig &config, std::vector<float> &HeightMap) {
    HeightMap.resize(config.size * config.size);

    float invScale = (10.0f / config.scale);

    srand(config.seed);

    std::vector<glm::vec2> OctaveOffsets(config.octave);

    float MinValue = std::numeric_limits<float>::max();
    float MaxValue = std::numeric_limits<float>::lowest();


    for (int i = 0; i < config.octave; i++) {
        float offsetX = (float)(rand() % 200000 - 100000);
        float offsety = (float)(rand() % 200000 - 100000);
        OctaveOffsets[i] = glm::vec2(offsetX, offsety);
    }


    for (int row = 0; row < config.size; row++) {
        for (int col = 0; col < config.size; col++) {

            float theta = glm::pi<float>() * row / (config.size - 1);
            float phi   = 2.0f * glm::pi<float>() * col / (config.size - 1);
            glm::vec3 dir(sin(theta) * cos(phi), cos(theta), sin(theta) * sin(phi));

            float sum = 0.0f;
            float Freq = 1.0f;
            float Amplitude = 1.0f;

            for (int Oct = 0; Oct < config.octave; Oct++) {
                glm::vec3 sample = dir * Freq * invScale + glm::vec3(OctaveOffsets[Oct].x, OctaveOffsets[Oct].y, OctaveOffsets[Oct].x);

                float p = glm::perlin(sample) * Amplitude;
                sum += p;

                Freq *= config.lacunarity;
                Amplitude *= config.persistence;
            }
            HeightMap[row * config.size + col] = sum;

            MinValue = std::min(MinValue, sum);
            MaxValue = std::max(MaxValue, sum);
        }
    }

    // Normalize the vector
    if (MaxValue != MinValue) {
        float Range = MaxValue - MinValue;
        for (int i = 0; i < HeightMap.size(); i++) {
            float NormalizedHeight = (HeightMap[i] - MinValue) / Range;
            HeightMap[i] = NormalizedHeight;
        }
    }

}

void BuildMesh(const PerlinConfig &config, std::vector<float> &HeihgtMap, std::vector<GLfloat> &vertices, std::vector<GLuint> &indices, int colorScheme) {
    const int size = config.size;
    const size_t vertCount = static_cast<size_t>(size) * size;
    const size_t quadCount = static_cast<size_t>(size - 1) * (size - 1);

    // Clear the verticies and indecies so the program does not die
    // Faster with this, it knows the size
    vertices.resize(vertCount * 7);
    indices.resize(quadCount * 6);

    const float pi = glm::pi<float>();
    const float heightScale = 0.15f;

    // Avoid division by zero at the extremes at all costs
    const float wl = glm::clamp(config.waterLevel, 0.0f, 1.0f);

    const float invWl = 1.0f / wl;
    const float invLand = 1.0f / (1.0f - wl);

    const float invSegments = 1.0f / (size - 1);


    // We create a triangle table so we do not go to space with time complexity or what ever is it called | !^2
    std::vector<float> sinTheta(size), cosTheta(size);
    std::vector<float> sinPhi(size), cosPhi(size);
    for (int i = 0; i < size; i++) {
        float theta = pi * i * invSegments;
        float phi = 2.0f * pi * i * invSegments;
        sinTheta[i] = std::sin(theta);
        cosTheta[i] = std::cos(theta);
        sinPhi[i] = std::sin(phi);
        cosPhi[i] = std::cos(phi);
    }

    const auto &colorSchemeNow = PerlinColorSchemes[colorScheme];

    GLfloat *v = vertices.data();

    for (int row = 0; row < config.size; row++) {
        const float st = sinTheta[row];
        const float ct = cosTheta[row];
        const float *hRow = &HeihgtMap[static_cast<size_t>(row) * size];

        for (int col = 0; col < config.size; col++) {
            const float h = hRow[col];

            const float radius = config.radius + (glm::max(h, wl) - wl) * heightScale;

            // Remap so the water level always lands on 0.4
            float colorT = (h < wl) ? h * invWl * 0.4f : 0.4f + (h - wl) * invLand * 0.6f;

            const glm::vec3 color = colorSchemeNow(colorT);
            const float depth = glm::clamp((wl - h) * invWl, 0.0f, 1.0f);

            *v++ = st * cosPhi[col] * radius + config.offX;
            *v++ = ct * radius + config.offY;
            *v++ = st * sinPhi[col] * radius + config.offZ;
            *v++ = color.r;
            *v++ = color.g;
            *v++ = color.b;
            *v++ = depth;
        }
    }

    // Create the indices so i can see what i am doing (i have no idea, maybe some)
    GLuint *idx = indices.data();
    for (int row = 0; row < size - 1; row++) {
        for (int col = 0; col < size - 1; col++) {
            const GLuint tl = row * size + col;
            const GLuint tr = tl + 1;
            const GLuint bl = tl + size;
            const GLuint br = bl + 1;

            *idx++ = tl; *idx++ = bl; *idx++ = tr;
            *idx++ = tr; *idx++ = bl; *idx++ = br;
        }
    }
}