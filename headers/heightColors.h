//
// Created by neutron on 14.12.2026.
//

#ifndef PERLINNOISETSET_HEIGHTCOLORS_H
#define PERLINNOISETSET_HEIGHTCOLORS_H

#include <ctime>
#include <bits/locale_classes.h>


// colors
namespace PerlinColorScheme {
    inline glm::vec3 HeightColorGreen(float t) {
        const glm::vec3 water (0.10f, 0.35f, 0.80f); // blue
        const glm::vec3 sand  (0.85f, 0.80f, 0.55f); // yellowish
        const glm::vec3 grass (0.20f, 0.60f, 0.20f); // green
        const glm::vec3 rock  (0.40f, 0.28f, 0.15f); // brownish
        const glm::vec3 snow  (1.00f, 1.00f, 1.00f); // white

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }


    inline glm::vec3 HeightColorRed(float t) {
        const glm::vec3 water (1.0f,   0.843f, 0.0f);    // blue
        const glm::vec3 sand  (1.0f,   0.498f, 0.314f);  // coral
        const glm::vec3 grass (0.863f, 0.078f, 0.235f);  // crimson
        const glm::vec3 rock  (0.5f,   0.0f,   0.0f);    // maron
        const glm::vec3 snow  (1.00f,  1.00f,  1.00f);   // white

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorYellow(float t) {
        const glm::vec3 water (0.10f, 0.80f, 0.35f); // green
        const glm::vec3 sand  (0.85f, 0.80f, 0.55f); // yellowish
        const glm::vec3 grass (1.00f, 0.84f, 0.00f); // yellow-gold maybe
        const glm::vec3 rock  (0.20f, 0.28f, 0.25f); // gray-rock color
        const glm::vec3 snow  (1.00f, 1.00f, 1.00f); // white

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorIce(float t) {
        const glm::vec3 water (0.12f, 0.35f, 0.55f); // deep frozen-sea blue
        const glm::vec3 sand  (0.62f, 0.80f, 0.90f); // pale glacial blue
        const glm::vec3 grass (0.78f, 0.90f, 0.96f); // frosty light blue
        const glm::vec3 rock  (0.35f, 0.42f, 0.52f); // cold slate blue-gray
        const glm::vec3 snow  (0.96f, 0.98f, 1.00f); // bluish-white snow

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorPurple(float t) {
        const glm::vec3 water (0.20f, 0.08f, 0.45f); // deep violet sea
        const glm::vec3 sand  (0.75f, 0.55f, 0.85f); // pale lavender shoreline
        const glm::vec3 grass (0.60f, 0.30f, 0.75f); // rich amethyst
        const glm::vec3 rock  (0.28f, 0.18f, 0.35f); // dark plum-gray
        const glm::vec3 snow  (0.95f, 0.90f, 1.00f); // pinkish-white peaks

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorDead(float t) {
        const glm::vec3 water (0.18f, 0.22f, 0.12f); // toxic sludge, murky olive-green
        const glm::vec3 sand  (0.45f, 0.38f, 0.28f); // dry ash-brown dust
        const glm::vec3 grass (0.30f, 0.26f, 0.22f); // burnt, ashen soil
        const glm::vec3 rock  (0.15f, 0.13f, 0.12f); // charred black rock
        const glm::vec3 snow  (0.62f, 0.58f, 0.55f); // gray volcanic ash on the peaks

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorLava(float t) {
        const glm::vec3 water (1.00f, 0.35f, 0.05f); // molten lava lakes
        const glm::vec3 sand  (0.55f, 0.15f, 0.05f); // cooling red crust
        const glm::vec3 grass (0.25f, 0.08f, 0.06f); // dark basalt plains
        const glm::vec3 rock  (0.10f, 0.08f, 0.08f); // black volcanic rock
        const glm::vec3 snow  (0.45f, 0.42f, 0.40f); // gray ash-capped peaks

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorDesert(float t) {
        const glm::vec3 water (0.15f, 0.55f, 0.60f); // rare turquoise oasis
        const glm::vec3 sand  (0.93f, 0.80f, 0.55f); // pale golden dunes
        const glm::vec3 grass (0.80f, 0.55f, 0.30f); // orange sandstone
        const glm::vec3 rock  (0.55f, 0.28f, 0.18f); // red canyon rock
        const glm::vec3 snow  (0.96f, 0.90f, 0.80f); // bleached cream peaks

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorNeon(float t) {
        const glm::vec3 water (0.05f, 0.05f, 0.25f); // dark midnight navy
        const glm::vec3 sand  (0.00f, 0.90f, 0.95f); // electric cyan
        const glm::vec3 grass (1.00f, 0.10f, 0.60f); // hot neon pink
        const glm::vec3 rock  (0.35f, 0.10f, 0.65f); // deep synthwave purple
        const glm::vec3 snow  (1.00f, 0.95f, 0.30f); // glowing yellow peaks

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorMars(float t) {
        const glm::vec3 water (0.30f, 0.15f, 0.12f); // dark dried-up seabed
        const glm::vec3 sand  (0.75f, 0.45f, 0.28f); // rusty orange dust
        const glm::vec3 grass (0.68f, 0.32f, 0.18f); // iron-oxide red plains
        const glm::vec3 rock  (0.40f, 0.22f, 0.16f); // brown-red highlands
        const glm::vec3 snow  (0.92f, 0.88f, 0.85f); // thin frost on the summits

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorAutumn(float t) {
        const glm::vec3 water (0.20f, 0.35f, 0.45f); // cool gray-blue lake
        const glm::vec3 sand  (0.80f, 0.65f, 0.35f); // dry straw-gold
        const glm::vec3 grass (0.85f, 0.40f, 0.10f); // burnt-orange foliage
        const glm::vec3 rock  (0.45f, 0.20f, 0.12f); // reddish-brown bark and stone
        const glm::vec3 snow  (0.95f, 0.88f, 0.75f); // warm cream, first frost

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorCandy(float t) {
        const glm::vec3 water (0.55f, 0.80f, 1.00f); // bubblegum blue
        const glm::vec3 sand  (1.00f, 0.90f, 0.70f); // vanilla cream
        const glm::vec3 grass (1.00f, 0.60f, 0.80f); // cotton-candy pink
        const glm::vec3 rock  (0.60f, 0.35f, 0.25f); // chocolate
        const glm::vec3 snow  (1.00f, 1.00f, 1.00f); // powdered sugar

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorFullGray(float t) {
        const glm::vec3 water (0.70f, 0.70f, 0.70f); // bubblegum blue
        const glm::vec3 sand  (0.60f, 0.60f, 0.60f); // vanilla cream
        const glm::vec3 grass (0.50f, 0.50f, 0.50f); // cotton-candy pink
        const glm::vec3 rock  (0.40f, 0.40f, 0.40f); // chocolate
        const glm::vec3 snow  (0.30f, 0.30f, 0.30f); // powdered sugar

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }


    // Always last -- KEEP IN MIND -- OR i will kill you
    inline glm::vec3 HeightColorRandom(float t) {
        srand(time(NULL));
        const glm::vec3 water ((float)(rand() % 100) / 100, (float)(rand() % 100) / 100, (float)(rand() % 100) / 100); // rand
        const glm::vec3 sand  ((float)(rand() % 100) / 100, (float)(rand() % 100) / 100, (float)(rand() % 100) / 100); // rand
        const glm::vec3 grass ((float)(rand() % 100) / 100, (float)(rand() % 100) / 100, (float)(rand() % 100) / 100); // rand
        const glm::vec3 rock  ((float)(rand() % 100) / 100, (float)(rand() % 100) / 100, (float)(rand() % 100) / 100); // rand
        const glm::vec3 snow  ((float)(rand() % 100) / 100, (float)(rand() % 100) / 100, (float)(rand() % 100) / 100); // rand

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }
}


// Make sure random is allways last or we die
inline std::vector<std::function<glm::vec3(float t)>> PerlinColorSchemes = {
    PerlinColorScheme::HeightColorGreen,
    PerlinColorScheme::HeightColorRed,
    PerlinColorScheme::HeightColorYellow,
    PerlinColorScheme::HeightColorIce,
    PerlinColorScheme::HeightColorPurple,
    PerlinColorScheme::HeightColorDead,
    PerlinColorScheme::HeightColorLava,
    PerlinColorScheme::HeightColorDesert,
    PerlinColorScheme::HeightColorNeon,
    PerlinColorScheme::HeightColorMars,
    PerlinColorScheme::HeightColorAutumn,
    PerlinColorScheme::HeightColorCandy,
    PerlinColorScheme::HeightColorFullGray,
    PerlinColorScheme::HeightColorRandom
};

inline int colorShemesSize = PerlinColorSchemes.size();


#endif //PERLINNOISETSET_HEIGHTCOLORS_H
