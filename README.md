# Procedural Noise
A header only implementation of various procedural noise algorithms commonly used in computer graphics.
Each noise has 2D, 3D, and 4D versions. Noise functions that require gradients use unit vectors that are pregenerated.
The pregenerated vectors are distributed across the unit circle, unit sphere, and unit hypersphere, respectively, for 2D, 3D, and 4D.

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

# Texture Examples
### Perlin Noise
![Perlin Noise](example%20noise%20textures/perlin2.png)
### Simplex Noise
![Simplex Noise](example%20noise%20textures/simplex2.png)
### Worley Noise (Chebyshev Metric)
![Worley Noise (Chebyshev Metric)](example%20noise%20textures/worley2_chebyshev.png)
### Ridged Multifractal Perlin
![Ridged Multifractal Perlin](example%20noise%20textures/ridged_multi2_perlin.png)
