# Procedural Noise
A header only implementation of various procedural noise algorithms commonly used in computer graphics.
Each noise has 2D, 3D, and 4D versions. Noise functions that require gradients use unit vectors that are randomly pregenerated.
The pregenerated vectors are distributed across the unit circle, unit sphere, and unit hypersphere for 2D, 3D, and 4D, respectively.

# Noise Functions
- Main Algorithms
    - Value Noise
    - Perlin Noise
    - Simplex Noise
    - Worley Noise
      - With Euclidean, squared Euclidean, taxicab, and Chebyshev metrics
      - Results include both the closest and second closest feature point (F1 and F2)
      - F1 and F2 include the distance to the feature point, the ID of the cell, and the position of the feature point
- Fractal Noise
    - fBm (Fractional Brownian Motion)
    - Turblent Noise
    - Hetero Terrain
    - Hybrid Multifractal
    - Ridged Multifractal

# Example Code
### Noise Sampling
```C
#include <float.h>
#include <noise.h>
#include <stdio.h>

int main() {
    FVec3 point = {3.5123F, 1.421F, -2.0423F};

    float simplex = fbm3(point, 5, 2.0F, 0.5F, simplex3);
    printf("Simplex fBm: %.*g\n", FLT_DIG, simplex);

    WorleyResult3 worley = worley3(point, 1.0F, METRIC_EUCLIDEAN);
    printf("Worley F2 distance: %.*g\n", FLT_DIG, worley.f2.dist);

    float perlin = perlin3(point);
    printf("Perlin: %.*g\n", FLT_DIG, perlin);
}
```
### Expected Output
```
Simplex fBm: -0.0983722
Worley F2 distance: 0.596725
Perlin: -0.239871
```
### Texture Generation
```c
#include <noise.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    const int width = 512;
    const int height = 512;
    const float scale = 5.0F;

    uint8_t* buffer = malloc(sizeof(uint8_t) * width * height);
    if (buffer == NULL) {
        return 1;
    }

    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; ++x) {
            FVec2 pos = {(float)x / width * scale, (float)y / height * scale};
            float noise = fbm2(pos, 5, 2.0F, 0.5F, perlin2);
            buffer[x + width * y] = noise * 127.5F + 127.5F;
            printf("%d %d\n", x, y);
        }
    }

    FILE* file = fopen("fbm_perlin.pgm", "wb");
    if (file == NULL) {
        return 1;
    }

    fprintf(file, "P5\n%d %d\n255\n", width, height);
    fwrite(buffer, sizeof(uint8_t), width * height, file);

    fclose(file);
    free(buffer);

    return 0;
}
```
### Expected Output
![fBm Perlin](example_noise_textures/fbm_perlin.png)

# Texture Examples
### Perlin Noise
![Perlin Noise](example_noise_textures/perlin2.png)
### Simplex Noise
![Simplex Noise](example_noise_textures/simplex2.png)
### Worley Noise (Chebyshev Metric)
![Worley Noise (Chebyshev Metric)](example_noise_textures/worley2_chebyshev.png)
### Ridged Multifractal Perlin
![Ridged Multifractal Perlin](example_noise_textures/ridged_multi2_perlin.png)
