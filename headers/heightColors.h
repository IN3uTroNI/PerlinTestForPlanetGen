//
// Created by neutron on 14.12.2026.
//

#ifndef PERLINNOISETSET_HEIGHTCOLORS_H
#define PERLINNOISETSET_HEIGHTCOLORS_H

#include <ctime>
#include <bits/locale_classes.h>
inline float Water[3] = {0.0f, 0.0f, 0.0f};
inline float Sand[3] = {0.0f, 0.0f, 0.0f};
inline float Grass[3] = {0.0f, 0.0f, 0.0f};
inline float Rock[3] = {0.0f, 0.0f, 0.0f};
inline float Snow[3] = {0.0f, 0.0f, 0.0f};

// colors
namespace PerlinColorScheme {

    inline glm::vec3 HeightColorEarth(float t) {
        const glm::vec3 water (0.10f, 0.35f, 0.80f); // deep ocean blue
        const glm::vec3 sand  (0.85f, 0.80f, 0.55f); // beaches
        const glm::vec3 grass (0.20f, 0.60f, 0.20f); // forests and grassland
        const glm::vec3 rock  (0.40f, 0.28f, 0.15f); // mountain rock
        const glm::vec3 snow  (1.00f, 1.00f, 1.00f); // snowcaps

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorMercury(float t) {
        const glm::vec3 water (0.25f, 0.23f, 0.22f); // dark basalt basins
        const glm::vec3 sand  (0.45f, 0.42f, 0.40f); // dusty gray plains
        const glm::vec3 grass (0.58f, 0.55f, 0.52f); // cratered terrain
        const glm::vec3 rock  (0.68f, 0.64f, 0.60f); // light brownish-gray highlands
        const glm::vec3 snow  (0.82f, 0.80f, 0.78f); // bright crater rims

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorVenus(float t) {
        const glm::vec3 water (0.55f, 0.30f, 0.10f); // dark sulfurous lowlands
        const glm::vec3 sand  (0.80f, 0.55f, 0.20f); // burnt orange plains
        const glm::vec3 grass (0.90f, 0.75f, 0.40f); // golden haze
        const glm::vec3 rock  (0.95f, 0.85f, 0.55f); // pale yellow cloud tops
        const glm::vec3 snow  (1.00f, 0.95f, 0.75f); // creamy bright peaks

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
        const glm::vec3 snow  (0.20f, 0.11f, 0.08f); // thin frost on the summits

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorJupiter(float t) {
        const glm::vec3 water (0.55f, 0.35f, 0.22f); // dark brown belts
        const glm::vec3 sand  (0.85f, 0.65f, 0.45f); // tan bands
        const glm::vec3 grass (0.93f, 0.88f, 0.78f); // cream zones
        const glm::vec3 rock  (0.75f, 0.42f, 0.25f); // Great Red Spot rust
        const glm::vec3 snow  (0.98f, 0.95f, 0.90f); // white ammonia clouds

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorSaturn(float t) {
        const glm::vec3 water (0.55f, 0.45f, 0.28f); // dark golden-brown depths
        const glm::vec3 sand  (0.75f, 0.65f, 0.42f); // butterscotch bands
        const glm::vec3 grass (0.88f, 0.80f, 0.58f); // pale gold
        const glm::vec3 rock  (0.80f, 0.68f, 0.45f); // ochre ring shadows
        const glm::vec3 snow  (0.95f, 0.92f, 0.80f); // creamy highlights

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorUranus(float t) {
        const glm::vec3 water (0.20f, 0.55f, 0.62f); // deep teal methane haze
        const glm::vec3 sand  (0.45f, 0.78f, 0.82f); // aquamarine
        const glm::vec3 grass (0.65f, 0.90f, 0.92f); // pale cyan
        const glm::vec3 rock  (0.55f, 0.82f, 0.88f); // icy blue-green
        const glm::vec3 snow  (0.88f, 0.97f, 0.98f); // near-white ice clouds

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorNeptune(float t) {
        const glm::vec3 water (0.05f, 0.10f, 0.45f); // deep midnight blue
        const glm::vec3 sand  (0.15f, 0.30f, 0.75f); // rich azure
        const glm::vec3 grass (0.25f, 0.45f, 0.90f); // vivid cobalt
        const glm::vec3 rock  (0.40f, 0.60f, 0.95f); // bright sky blue
        const glm::vec3 snow  (0.85f, 0.92f, 1.00f); // white cirrus streaks

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorPluto(float t) {
        const glm::vec3 water (0.35f, 0.20f, 0.15f); // dark tholin brown
        const glm::vec3 sand  (0.65f, 0.45f, 0.35f); // reddish-tan plains
        const glm::vec3 grass (0.80f, 0.65f, 0.55f); // pinkish-beige
        const glm::vec3 rock  (0.88f, 0.80f, 0.72f); // pale cream
        const glm::vec3 snow  (0.97f, 0.93f, 0.90f); // nitrogen-ice "heart"

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorMoon(float t) {
        const glm::vec3 water (0.20f, 0.20f, 0.21f); // dark maria basalt
        const glm::vec3 sand  (0.40f, 0.40f, 0.41f); // regolith
        const glm::vec3 grass (0.55f, 0.55f, 0.55f); // mid-gray plains
        const glm::vec3 rock  (0.70f, 0.70f, 0.70f); // light highlands
        const glm::vec3 snow  (0.90f, 0.90f, 0.90f); // bright crater rays

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorIo(float t) {
        const glm::vec3 water (0.30f, 0.25f, 0.10f); // dark volcanic calderas
        const glm::vec3 sand  (0.80f, 0.70f, 0.15f); // sulfur yellow
        const glm::vec3 grass (0.95f, 0.90f, 0.35f); // bright yellow plains
        const glm::vec3 rock  (0.85f, 0.45f, 0.15f); // orange sulfur flows
        const glm::vec3 snow  (0.95f, 0.95f, 0.90f); // sulfur dioxide frost

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorEuropa(float t) {
        const glm::vec3 water (0.45f, 0.25f, 0.15f); // reddish-brown cracks (lineae)
        const glm::vec3 sand  (0.70f, 0.55f, 0.45f); // stained ice
        const glm::vec3 grass (0.85f, 0.80f, 0.75f); // dirty ice
        const glm::vec3 rock  (0.90f, 0.90f, 0.88f); // pale ice crust
        const glm::vec3 snow  (0.98f, 0.98f, 1.00f); // pure white ice

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorTitan(float t) {
        const glm::vec3 water (0.45f, 0.30f, 0.05f); // dark hydrocarbon lakes
        const glm::vec3 sand  (0.75f, 0.50f, 0.15f); // orange-brown dunes
        const glm::vec3 grass (0.90f, 0.65f, 0.20f); // amber haze
        const glm::vec3 rock  (0.95f, 0.75f, 0.35f); // golden-orange smog
        const glm::vec3 snow  (0.98f, 0.88f, 0.55f); // pale yellow upper haze

        if (t < 0.40f) return water;
        if (t < 0.48f) return glm::mix(water, sand,  (t - 0.40f) / 0.08f);
        if (t < 0.55f) return glm::mix(sand,  grass, (t - 0.48f) / 0.07f);
        if (t < 0.70f) return glm::mix(grass, rock,  (t - 0.55f) / 0.15f);
        if (t < 0.85f) return glm::mix(rock,  snow,  (t - 0.70f) / 0.15f);
        return snow;
    }

    inline glm::vec3 HeightColorCustom(float t) {
        srand(time(NULL));
        const glm::vec3 water (Water[0], Water[1], Water[2]);
        const glm::vec3 sand  (Sand[0],  Sand[1],  Sand[2]);
        const glm::vec3 grass (Grass[0], Grass[1], Grass[2]);
        const glm::vec3 rock  (Rock[0],  Rock[1],  Rock[2]);
        const glm::vec3 snow  (Snow[0],  Snow[1],  Snow[2]);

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
    PerlinColorScheme::HeightColorEarth,    // Earth
    PerlinColorScheme::HeightColorMercury,  // Mercury
    PerlinColorScheme::HeightColorVenus,    // Venus
    PerlinColorScheme::HeightColorMars,     // Mars
    PerlinColorScheme::HeightColorJupiter,  // Jupiter
    PerlinColorScheme::HeightColorSaturn,   // Saturn
    PerlinColorScheme::HeightColorUranus,   // Uranus
    PerlinColorScheme::HeightColorNeptune,  // Neptun
    PerlinColorScheme::HeightColorPluto,    // Pluto
    PerlinColorScheme::HeightColorMoon,     // Moon
    PerlinColorScheme::HeightColorIo,       // Io
    PerlinColorScheme::HeightColorEuropa,   // Europa
    PerlinColorScheme::HeightColorTitan,    // Titan
    PerlinColorScheme::HeightColorCustom,   // Custom
    PerlinColorScheme::HeightColorRandom    // Random
};
inline int colorShemesSize = PerlinColorSchemes.size();

inline const char* schemeNames[] = {
    "Earth", "Mercury", "Venus", "Mars", "Jupiter", "Saturn", "Uranus",
    "Neptune", "Pluto", "Moon", "Io", "Europa", "Titan", "Custom", "Random"
};


#endif //PERLINNOISETSET_HEIGHTCOLORS_H
