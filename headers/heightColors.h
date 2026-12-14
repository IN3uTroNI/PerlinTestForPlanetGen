//
// Created by neutron on 14.12.2026.
//

#ifndef PERLINNOISETSET_HEIGHTCOLORS_H
#define PERLINNOISETSET_HEIGHTCOLORS_H


// colors
inline glm::vec3 HeightColorGreen(float t) {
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


inline glm::vec3 HeightColorRed(float t) {
    const glm::vec3 water (1.0f, 0.843f, 0.0f); // blue
    const glm::vec3 sand  (1.0f, 0.498f, 0.314f); // coral
    const glm::vec3 grass (0.863f, 0.078f, 0.235f); // crimson
    const glm::vec3 rock  (0.5f, 0.0f, 0.0f); // maron
    const glm::vec3 snow  (1.00f, 1.00f, 1.00f); // white

    if (t < 0.40f) return water;
    if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
    if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
    if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
    if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
    return snow;
}


#endif //PERLINNOISETSET_HEIGHTCOLORS_H
