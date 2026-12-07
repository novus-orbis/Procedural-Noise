// Some AI generated tests for each noise type

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "noise.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

enum { IMAGE_WIDTH = 512, IMAGE_HEIGHT = 512 };
#define COORDINATE_SCALE 15.0F

typedef float (*NoiseFunction)(FVec2);

static float fbm_perlin2(FVec2 pos) {
    return fbm2(pos, 6, 2.0F, 0.5F, perlin2);
}

static float turbulence_perlin2(FVec2 pos) {
    return turbulent2(pos, 6, 2.0F, 0.5F, perlin2);
}

static float hetero_terrain_perlin2(FVec2 pos) {
    return hetero_terrain2(pos, 6, 2.0F, 0.5F, 0.5F, perlin2);
}

static float hybrid_multifractal_perlin2(FVec2 pos) {
    return hybrid_multifract2(pos, 6, 2.0F, 0.5F, 0.5F, perlin2);
}

static float ridged_multifractal_perlin2(FVec2 pos) {
    return ridged_multi2(pos, 6, 2.0F, 0.5F, 1.0F, 2.0F, perlin2);
}

static float worley_euclidean2(FVec2 pos) {
    return worley2(pos, 1.0F, METRIC_EUCLIDEAN).f1.dist;
}

static float worley_squared_euclidean2(FVec2 pos) {
    return worley2(pos, 1.0F, METRIC_SQUARED_EUCLIDEAN).f1.dist;
}

static float worley_taxicab2(FVec2 pos) {
    return worley2(pos, 1.0F, METRIC_TAXICAB).f1.dist;
}

static float worley_chebyshev2(FVec2 pos) {
    return worley2(pos, 1.0F, METRIC_CHEBYSHEV).f1.dist;
}

static int write_noise_png(const char* output_directory, const char* name, NoiseFunction noise) {
    const size_t pixel_count = (size_t)IMAGE_WIDTH * IMAGE_HEIGHT;
    float* samples = (float*)malloc(pixel_count * sizeof(*samples));
    unsigned char* pixels = (unsigned char*)malloc(pixel_count);
    char path[1024];

    if (samples == NULL || pixels == NULL) {
        fprintf(stderr, "Unable to allocate image buffer for %s\n", name);
        free(samples);
        free(pixels);
        return 0;
    }

    float min_value = INFINITY;
    float max_value = -INFINITY;

    for (int y = 0; y < IMAGE_HEIGHT; ++y) {
        for (int x = 0; x < IMAGE_WIDTH; ++x) {
            const FVec2 position = {
                COORDINATE_SCALE * (float)x / (float)(IMAGE_WIDTH - 1),
                COORDINATE_SCALE * (float)y / (float)(IMAGE_HEIGHT - 1),
            };
            const size_t index = (size_t)y * IMAGE_WIDTH + (size_t)x;
            const float sample = noise(position);

            if (!isfinite(sample)) {
                fprintf(stderr, "%s produced a non-finite value at (%d, %d)\n", name, x, y);
                free(samples);
                free(pixels);
                return 0;
            }

            samples[index] = sample;
            if (sample < min_value) {
                min_value = sample;
            }
            if (sample > max_value) {
                max_value = sample;
            }
        }
    }

    const float range = max_value - min_value;
    for (size_t i = 0; i < pixel_count; ++i) {
        const float normalized = (range > 0.0F) ? (samples[i] - min_value) / range : 0.5F;
        pixels[i] = (unsigned char)(normalized * 255.0F + 0.5F);
    }

    const size_t directory_length = strlen(output_directory);
    const char* separator = (directory_length > 0 &&
                             (output_directory[directory_length - 1] == '/' ||
                              output_directory[directory_length - 1] == '\\'))
                                ? ""
                                : "/";
    const int path_length = snprintf(path, sizeof(path), "%s%s%s.png", output_directory, separator, name);
    if (path_length < 0 || (size_t)path_length >= sizeof(path)) {
        fprintf(stderr, "Output path is too long for %s\n", name);
        free(samples);
        free(pixels);
        return 0;
    }

    const int written = stbi_write_png(path, IMAGE_WIDTH, IMAGE_HEIGHT, 1, pixels, IMAGE_WIDTH);
    free(samples);
    free(pixels);

    if (!written) {
        fprintf(stderr, "Failed to write %s\n", path);
        return 0;
    }

    printf("Wrote %s (%dx%d, samples over [0, %.1f]^2; values normalized per image)\n",
           path, IMAGE_WIDTH, IMAGE_HEIGHT, COORDINATE_SCALE);
    return 1;
}

int main(int argc, char** argv) {
    const char* output_directory = (argc > 1) ? argv[1] : ".";
    static const struct {
        const char* name;
        NoiseFunction function;
    } images[] = {
        {"value2", value2},
        {"perlin2", perlin2},
        {"simplex2", simplex2},
        {"worley2_euclidean", worley_euclidean2},
        {"worley2_squared_euclidean", worley_squared_euclidean2},
        {"worley2_taxicab", worley_taxicab2},
        {"worley2_chebyshev", worley_chebyshev2},
        {"fbm2_perlin", fbm_perlin2},
        {"turbulent2_perlin", turbulence_perlin2},
        {"hetero_terrain2_perlin", hetero_terrain_perlin2},
        {"hybrid_multifract2_perlin", hybrid_multifractal_perlin2},
        {"ridged_multi2_perlin", ridged_multifractal_perlin2},
    };

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [output-directory]\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < sizeof(images) / sizeof(images[0]); ++i) {
        if (!write_noise_png(output_directory, images[i].name, images[i].function)) {
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}