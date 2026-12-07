//
// Created by neutron on 29.11.2026.
//

#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>
#include <glm/gtc/constants.hpp>
#include "headers/Perlin.h"

// colors
glm::vec3 HeightColor(float t) {
    const glm::vec3 water (0.10f, 0.35f, 0.80f); // blue
    const glm::vec3 sand  (0.85f, 0.80f, 0.55f); // yellowish
    const glm::vec3 grass (0.20f, 0.60f, 0.20f); // green
    const glm::vec3 rock  (0.40f, 0.28f, 0.15f); // gray
    const glm::vec3 snow  (1.00f, 1.00f, 1.00f); // white

    if (t < 0.40f) return water;
    if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
    if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
    if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
    if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
    return snow;
}



void CreatePerlin(PerlinConfig &config, std::vector<float> &HeightMap) {
    HeightMap.resize(config.size * config.size);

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
                glm::vec3 sample = dir * Freq * (10.0f / config.scale)
                             + glm::vec3(OctaveOffsets[Oct].x, OctaveOffsets[Oct].y, OctaveOffsets[Oct].x);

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

void BuildMesh(const PerlinConfig &config, std::vector<float> &HeihgtMap, std::vector<GLfloat> &vertices, std::vector<GLuint> &indices) {
    // clear the verticies so they do not become to big and destroy the univers
    vertices.clear();
    indices.clear();
    // reserv memory in advance
    vertices.reserve(config.size * config.size * 6);
    indices.reserve((config.size - 1) * (config.size - 1) * 6);

    const float pi = glm::pi<float>();
    const float heightScale = 0.15f;

    // PLace one vertex per heightmap cell: x, y, z, and colors(maybe) // Depends how lazy i am
    for (int row = 0; row < config.size; row++) {
        for (int col = 0; col < config.size; col++) {
            float h = HeihgtMap[row * config.size + col];

            // All acros the world did Mos Craciun reach // spread the grid on a sphere
            float theta = pi * row / (config.size - 1);
            float phi = 2.0f * pi * col / (config.size - 1);

            glm::vec3 dir(sin(theta) * cos(phi), cos(theta), sin(theta) * sin(phi));

            float land = glm::max(h, 0.4f);
            float radius = 1.0f + (land - 0.4f) * heightScale;


            // Perlin maybe the coloros
            glm::vec3 pos = dir * radius;
            glm::vec3 color = HeightColor(h);

            float depth = glm::clamp((0.4f - h) / 0.4f, 0.0f, 1.0f);
            vertices.insert(vertices.end(), {pos.x, pos.y, pos.z, color.r, color.g, color.b, depth});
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