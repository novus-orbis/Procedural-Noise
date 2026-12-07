import numpy as np
import sys

def unit_vectors_2d(n):
    vectors = np.empty((n, 2), np.float32)

    for i in range(n):
        theta = 2.0 * np.pi / n * i
        vectors[i] = (np.cos(theta), np.sin(theta))

    return vectors

def unit_vectors_3d(n):
    if n == 1:
        return np.array([[0.0, 1.0, 0.0]], np.float32)

    GOLDEN_ANGLE = np.pi * (3.0 - np.sqrt(5.0))
    vectors = np.empty((n, 3), np.float32)

    for i in range(n):
        y = 1.0 - (2.0 * i) / (n - 1.0)

        r = np.sqrt(1.0 - y * y)
        theta = i * GOLDEN_ANGLE

        x = r * np.cos(theta)
        z = r * np.sin(theta)

        vectors[i] = (x, y, z)

    return vectors

def unit_vectors(n, dim, seed=0, candidates=20000):
    rng = np.random.default_rng(seed)

    points = rng.standard_normal((candidates, dim))
    points /= np.linalg.norm(points, axis=1, keepdims=True)

    sampled_indices = np.empty(n, dtype=np.int32)
    sampled_indices[0] = rng.integers(candidates)

    min_dists = np.full(points.shape[0], np.inf)

    for i in range(1, n):
        last_sampled = points[sampled_indices[i - 1]]
        dist_to_last = 2.0 - 2.0 * points @ last_sampled
        min_dists = np.minimum(min_dists, dist_to_last)

        sampled_indices[i] = np.argmax(min_dists)

    vectors = points[sampled_indices].astype(np.float32)
    return vectors

vectors = unit_vectors(64, 4)

# import matplotlib.pyplot as plt

# fig = plt.figure()
# ax = fig.add_subplot(projection='3d')

# x = vectors[:, 0]
# y = vectors[:, 1]
# z = vectors[:, 2]

# ax.scatter(x, y, z)

# plt.show()

# for i in range(vectors.shape[0]):
#     print('{', end='')

#     for j in range(vectors.shape[1]):
#         string = f'{vectors[i, j]:.9g}'
#         if string.rfind('.') < 0:
#             string += '.0F'
#         else:
#             string += 'F'

#         if j < vectors.shape[1] - 1:
#             print(f'{string}, ', end='')
#         else:
#             print(string, end='')

#     if i < vectors.shape[0] - 1:
#         print('}, ')
#     else:
#         print('}')

for j in range(vectors.shape[1]):
    print('{')

    col = 0
    for i in range(vectors.shape[0]):
        string = f'{vectors[i, j]:.9g}'
        if string.rfind('.') < 0:
            string += '.0F'
        else:
            string += 'F'

        if col == 0:
            print('    ', end='')

        if col < 7:
            print(f'{string}, ', end='')
        else:
            if i < vectors.shape[0] - 1:
                print(f'{string},')
                
            else:
                print(f'{string}')

        col = (col + 1) % 8

    if j < vectors.shape[1] - 1:
        print('}, ')
    else:
        print('}')