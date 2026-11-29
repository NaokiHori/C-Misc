# Real-Valued Fast Fourier Transform

Discrete Fourier transforms of real-valued signals and the corresponding inverse transform in `O(N log N)` operations.
Due to the complex-conjugate nature of the resulting signal, the output signal `X_k` is ordered as follows.

```
        0 : Re(X_{        0})
        1 : Re(X_{        1})
...
N / 2 - 1 : Re(X_{N / 2 - 1})
N / 2     : Re(X_{N / 2    })
N / 2 + 1 : Im(X_{N / 2 + 1})
N / 2 + 2 : Im(X_{N / 2 + 2})
...
N     - 2 : Im(X_{N     - 2})
N     - 1 : Im(X_{N     - 1})
```

The forward and backward transforms are defined as

```math
F_k
=
\sum_{i = 0}^{N - 1} f_i \exp \left( - j \frac{2 \pi i k}{N} \right)
```

and

```math
f_i
=
\frac{1}{N}
\sum_{k = 0}^{N - 1} F_k \exp \left( j \frac{2 \pi i k}{N} \right),
```

respectively, where $j$ is the imaginary unit.

## Caveat

This library is primarily developed for self-study purposes and is not intended for practical use.
The major limitations are as follows:

- Performance considerations are limited to the algorithmic context (not SIMD-ed, not cache-optimized).
- `nitems` (signal size) should be a multiple of `2`.

This algorithm relies on a complex DFT, which is `src/dft.c`.
The source is a naive `O(N^2)` stub provided only to make this directory self-contained.
Replace it with any implementation which satisfies the following:

- it works in-place on split-complex arrays (`reals`, `imags`, stride 1)
- the forward transform is not scaled, while the backward is divided by the number of points of the complex DFT `N / 2`

