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
    // Clear the verticies and indecies so the program does not die
    vertices.clear();
    indices.clear();

    // Faster with this, it knows the size
    vertices.reserve(config.size * config.size * 7);
    indices.reserve((config.size - 1) * (config.size - 1) * 7);

    const float pi = glm::pi<float>();
    const float heightScale = 0.15f;

    // Avoid division by zero at the extremes at all costs
    const float wl = glm::clamp(config.waterLevel, 0.01f, 0.99f);

    for (int row = 0; row < config.size; row++) {
        for (int col = 0; col < config.size; col++) {
            float h = HeihgtMap[row * config.size + col];

            float theta = pi * row / (config.size - 1);
            float phi = 2.0f * pi * col / (config.size - 1);

            glm::vec3 dir(sin(theta) * cos(phi), cos(theta), sin(theta) * sin(phi));

            float land = glm::max(h, wl);
            float radius = 1.0f + (land - wl) * heightScale;

            // Remap so the water level always lands on 0.4
            float colorT = (h < wl) ? (h / wl) * 0.4f : 0.4f + ((h - wl) / (1.0f - wl)) * 0.6f;

            glm::vec3 pos = dir * radius;
            glm::vec3 color = PerlinColorSchemes[colorScheme](colorT);

            float depth = glm::clamp((wl - h) / wl, 0.0f, 1.0f);
            vertices.insert(vertices.end(), {pos.x + config.offX, pos.y + config.offY, pos.z + config.offZ, color.r, color.g, color.b, depth});
        }
    }

    // Create the indices so i can see what i am doing (i have no idea, maybe some)
    for (int row = 0; row < config.size - 1; row++) {
        for (int col = 0; col < config.size - 1; col++) {
            GLuint topLeft = row * config.size + col;
            GLuint topRight = topLeft + 1;
            GLuint bottomLeft = topLeft + config.size;
            GLuint bottomRight = bottomLeft + 1;

            indices.insert(indices.end(), {topLeft, bottomLeft, topRight, topRight, bottomLeft, bottomRight});

        }
    }
}