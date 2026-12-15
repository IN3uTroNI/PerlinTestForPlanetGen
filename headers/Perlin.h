//
// Created by neutron on 29.11.2026.
//

#ifndef PERLINNOISETSET_PERLIN_H
#define PERLINNOISETSET_PERLIN_H

#pragma once

#include <vector>

#include "glad/glad.h"

struct PerlinConfig {
    int size = 256;
    float scale = 50.0f;
    int octave = 4;
    float lacunarity = 2.0f;
    float persistence = 0.5f;
    float radius = 1.0f;
    int seed = 0;
    float offX = 0.0f;
    float offY = 0.0f;
    float offZ = 0.0f;
    float waterLevel = 0.4f;

};

void CreatePerlin(PerlinConfig &config, std::vector<float> &HeihgtMap);
void BuildMesh(const PerlinConfig &config, std::vector<float> &HeihgtMap, std::vector<GLfloat> &vertices, std::vector<GLuint> &indices, int colorScheme);

#endif //PERLINNOISETSET_PERLIN_H
