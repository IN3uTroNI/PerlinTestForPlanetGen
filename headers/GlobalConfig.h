//
// Created by neutron on 12/16/26.
//

#ifndef PERLINNOISETSET_GLOBALCONFIG_H
#define PERLINNOISETSET_GLOBALCONFIG_H
#include <glm/vec3.hpp>

struct globalConfig {
    float speed = 0.0f, lightRadius = 0.4f;
    int colorScheme = 0;
    glm::vec3 LightPosition = {
        0.0f, 0.0f, 0.0f
    };
};


#endif //PERLINNOISETSET_GLOBALCONFIG_H
