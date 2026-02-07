# NumPy + CUDA 13.0 NVBLAS Build Notes

This document describes how to build NumPy with CUDA 13.0 GPU-accelerated BLAS via NVIDIA's NVBLAS library.

## Overview

- **Purpose**: GPU-accelerated linear algebra for NumPy via NVBLAS
- **Target GPU**: CUDA 13.0 compatible (SM120 Blackwell, etc.)
- **Approach**: NVBLAS LD_PRELOAD wrapper around standard NumPy
- **NumPy Version**: 2.3.4 (Python 3.13)

## Naming Convention

Following the PyTorch build pattern:

```
numpy-<version>-cuda<cudaver>-python<pyver>-nvblas
```

- **File**: `numpy-cuda.nix`
- **Package**: `numpy-234-cuda13_0-python313-nvblas` (for NumPy 2.3.4)

The version is compacted (no dots): `2.3.4` → `234`

The `-nvblas` suffix indicates the GPU acceleration method (NVBLAS interception).
Alternative suffixes for other BLAS backends: `-openblas`, `-mkl`

---

## How NVBLAS Works

Unlike rebuilding NumPy with a different BLAS backend, NVBLAS works as a **runtime interceptor**:

1. NumPy is built with standard OpenBLAS (CPU BLAS)
2. At runtime, `libnvblas.so` is loaded via `LD_PRELOAD`
3. NVBLAS intercepts Level-3 BLAS calls (gemm, syrk, trsm, etc.)
4. For matrices above a threshold size, operations are offloaded to cuBLAS on the GPU
5. Smaller operations fall back to the CPU BLAS library

### Accelerated Operations

NVBLAS accelerates these Level-3 BLAS routines:
- `gemm` - General matrix multiply (most common)
- `syrk` / `herk` - Symmetric/Hermitian rank-k update
- `syr2k` / `her2k` - Symmetric/Hermitian rank-2k update
- `trsm` - Triangular solve
- `trmm` - Triangular matrix multiply
- `symm` / `hemm` - Symmetric/Hermitian matrix multiply

---

## The Overlay Pattern

Like the PyTorch 2.10.0 build, we use overlays for CUDA 13.0:

```nix
overlays = [
  # Overlay 1: Use CUDA 13.0
  (final: prev: { cudaPackages = final.cudaPackages_13; })

  # Overlay 2: Patch MAGMA for CUDA 13.0 compatibility (for scipy/other deps)
  (final: prev: {
    magma = prev.magma.overrideAttrs (oldAttrs: {
      patches = (oldAttrs.patches or []) ++ [
        (final.fetchpatch {
          name = "cuda-13.0-clockrate-fix.patch";
          url = "https://github.com/icl-utk-edu/magma/commit/235aefb7b064954fce09d035c69907ba8a87cbcd.patch";
          hash = "sha256-i9InbxD5HtfonB/GyF9nQhFmok3jZ73RxGcIciGBGvU=";
        })
      ];
    });
  })
]
```

---

## Key Implementation Details

### Split Package Outputs

CUDA packages in nixpkgs use split outputs. For `libcublas`:

| Output | Contents |
|--------|----------|
| `libcublas` | LICENSE, nix-support, src |
| `libcublas.lib` | `libnvblas.so`, `libcublas.so`, `libcublasLt.so` |
| `libcublas.dev` | Headers |
| `libcublas.static` | Static libraries |
| `libcublas.stubs` | Stub libraries |

**Important**: Use `cudaPackages.libcublas.lib` to get the actual libraries!

`cuda_cudart` does NOT have split outputs - use it directly.

### NVBLAS Configuration

The `nvblas.conf` file is created at build time:

```
NVBLAS_CPU_BLAS_LIB /nix/store/.../libopenblas.so
NVBLAS_GPU_LIST ALL
NVBLAS_TILE_DIM 4096
NVBLAS_AUTOPIN_MEM_ENABLED
```

Key options:
- `NVBLAS_CPU_BLAS_LIB` - Required. Path to fallback CPU BLAS
- `NVBLAS_GPU_LIST` - Which GPUs to use (ALL, ALL0, or specific IDs)
- `NVBLAS_TILE_DIM` - Tile size for matrix partitioning
- `NVBLAS_AUTOPIN_MEM_ENABLED` - Pin memory for faster transfers

### Nix String Escaping

When embedding bash scripts in Nix multi-line strings, escape `$` as `''$`:

```nix
# Wrong - Nix tries to interpolate
export LD_PRELOAD="${LD_PRELOAD:+$LD_PRELOAD:}..."

# Correct - escaped for Nix
export LD_PRELOAD="''${LD_PRELOAD:+''$LD_PRELOAD:}..."
```

---

## Package Outputs

The `numpy-<ver>-python313-cuda13_0-nvblas` package provides:

| File | Purpose |
|------|---------|
| `bin/python-cuda` | Python interpreter with NVBLAS pre-loaded |
| `bin/numpy-cuda-run` | Run any Python script with NVBLAS |
| `bin/numpy-cuda-env` | Source to enable NVBLAS in current shell |
| `etc/nvblas.conf` | NVBLAS configuration |
| `lib/python3.13/site-packages/numpy` | Symlink to NumPy |

---

## Usage

### Run a script with NVBLAS

```bash
./result-numpy-cuda/bin/numpy-cuda-run my_script.py
```

### Interactive Python with NVBLAS

```bash
./result-numpy-cuda/bin/python-cuda
>>> import numpy as np
>>> A = np.random.rand(4000, 4000)
>>> B = np.random.rand(4000, 4000)
>>> C = np.dot(A, B)  # Offloaded to GPU
```

### Enable in current shell

```bash
source ./result-numpy-cuda/bin/numpy-cuda-env
python3 my_script.py  # NVBLAS active
```

---

## Verification

Run the test script:

```bash
./result-numpy-cuda/bin/numpy-cuda-run test_numpy_cuda.py
```

Expected output when NVBLAS is active:
- `LD_PRELOAD` contains `libnvblas.so`
- Large matrix operations should show higher GFLOPS

---

## Performance Considerations

### Measured Performance (RTX 5090)

| Matrix Size | Time (s) | GFLOPS | Notes |
|-------------|----------|--------|-------|
| 1000x1000 | 0.012 | 161 | GPU warmup overhead visible |
| 2000x2000 | 0.036 | 445 | Good GPU utilization |
| 4000x4000 | 0.22 | 579 | Near peak FP64 performance |
| 6000x6000 | 0.55 | 783 | Excellent GPU utilization (97%) |

During large matrix operations:
- GPU Utilization: 97%
- GPU Power: 496W / 575W
- GPU Memory: ~13GB allocated

### When NVBLAS Helps

- Large matrix operations (typically 1000x1000+)
- Repeated BLAS calls on large data
- Compute-bound workloads

### When NVBLAS May Not Help

- Small matrices (CPU-GPU transfer overhead dominates)
- Memory-bound operations
- Non-BLAS operations (most of NumPy)

### Tuning

Adjust `NVBLAS_TILE_DIM` in nvblas.conf:
- Larger tiles: Fewer GPU calls, more memory per call
- Smaller tiles: More parallelism, more overhead
- Default: 2048, our build uses 4096

---

## Comparison with CuPy

| Aspect | NumPy + NVBLAS | CuPy |
|--------|----------------|------|
| API | Standard NumPy | NumPy-like (different import) |
| Memory | CPU arrays | GPU arrays |
| Scope | Level-3 BLAS only | All operations |
| Transparency | Drop-in via LD_PRELOAD | Requires code changes |
| Best for | Existing NumPy code | New GPU-first code |

For full GPU acceleration of all NumPy-like operations, consider CuPy (planned for future build).

---

## Key Implementation Details (CBLAS Wrapper)

The main challenge was that NumPy uses **CBLAS interface** (cblas_dgemm, etc.) while NVBLAS provides **Fortran BLAS interface** (dgemm_, etc.). Additionally, nixpkgs OpenBLAS bundles both interfaces in one library, making LD_PRELOAD interception impossible for internal calls.

### Solution: CBLAS Wrapper Library

We create a custom CBLAS wrapper (`cblas_nvblas_wrapper.c`) that:
1. Exports CBLAS symbols (cblas_dgemm, cblas_sgemm, etc.)
2. Internally calls Fortran BLAS symbols (dgemm_, sgemm_, etc.) as **external** symbols
3. When NVBLAS is preloaded, it intercepts these external Fortran BLAS calls

### Critical Fix: ILP64 (64-bit integers)

The nixpkgs OpenBLAS uses **ILP64** (64-bit integers) for its Fortran BLAS interface. The wrapper must use `int64_t` (typedef'd as `blasint`) for all BLAS integer parameters:

```c
typedef int64_t blasint;

extern void dgemm_(const char*, const char*, const blasint*, const blasint*, const blasint*,
                   const double*, const double*, const blasint*, const double*, const blasint*,
                   const double*, double*, const blasint*);
```

Using 32-bit `int` causes segfaults or "illegal parameter value" errors.

### Row-Major to Column-Major Conversion

CBLAS supports row-major order, but Fortran BLAS is column-major. The wrapper handles this by:
1. Swapping A and B matrix pointers
2. Swapping M and N dimensions
3. Swapping TRANSA and TRANSB flags

---

## References

- [NVBLAS Documentation](https://docs.nvidia.com/cuda/nvblas/index.html)
- [cuBLAS Library](https://developer.nvidia.com/cublas)
- [NumPy BLAS Configuration](https://numpy.org/doc/stable/user/building.html)
- [PyTorch 2.10.0 + CUDA 13.0 Build Notes](pytorch-2.10-cuda13-build-notes.md)
