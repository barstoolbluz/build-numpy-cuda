# NumPy with CUDA 13.0 NVBLAS acceleration
# Package name: numpy-<version>-cuda13_0-python313-nvblas
#
# This package provides NumPy with GPU-accelerated BLAS via NVIDIA's NVBLAS library.
# NVBLAS intercepts Level-3 BLAS calls and routes them to cuBLAS on the GPU.
# Other BLAS operations use OpenBLAS as fallback.
#
# Strategy: Patch NumPy's libraries to use a wrapper libblas that loads NVBLAS first,
# then falls back to OpenBLAS for symbols NVBLAS doesn't provide.
#
# Target: CUDA 13.0 (Blackwell SM120 compatible)
# Naming convention: numpy-<version>-cuda<cudaver>-python<pyver>-nvblas

{ pkgs ? import <nixpkgs> {} }:

let
  # Pin nixpkgs with CUDA 13.0 support
  nixpkgs_pinned = import (builtins.fetchTarball {
    url = "https://github.com/NixOS/nixpkgs/archive/6a030d535719c5190187c4cec156f335e95e3211.tar.gz";
  }) {
    config = {
      allowUnfree = true;
      cudaSupport = true;
    };
    overlays = [
      # Overlay 1: Use CUDA 13.0
      (final: prev: { cudaPackages = final.cudaPackages_13; })

      # Overlay 2: Patch MAGMA for CUDA 13.0 compatibility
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
    ];
  };

  # Get CUDA 13.0 packages
  cudaPackages = nixpkgs_pinned.cudaPackages_13;
  libcublas_lib = cudaPackages.libcublas.lib;
  cuda_cudart = cudaPackages.cuda_cudart;

  # Base NumPy from pinned nixpkgs (Python 3.13)
  python = nixpkgs_pinned.python313;
  numpy = python.pkgs.numpy;

  # OpenBLAS for CPU fallback
  openblas = nixpkgs_pinned.openblas;

  # The original blas-3 package that NumPy uses
  blas = nixpkgs_pinned.blas;

  # Version string without dots
  numpyVersionShort = builtins.replaceStrings ["."] [""] numpy.version;

in nixpkgs_pinned.stdenv.mkDerivation rec {
  pname = "numpy-${numpyVersionShort}-cuda13_0-python313-nvblas";
  version = numpy.version;

  dontUnpack = true;

  nativeBuildInputs = [
    nixpkgs_pinned.makeWrapper
    nixpkgs_pinned.patchelf
  ];

  buildInputs = [
    numpy
    libcublas_lib
    cuda_cudart
    openblas
    blas
    python
  ];

  installPhase = ''
    # Create output directories
    mkdir -p $out/bin
    mkdir -p $out/etc
    mkdir -p $out/lib/python${python.pythonVersion}/site-packages

    # Copy NumPy so we can patch it
    cp -r ${numpy}/${python.sitePackages}/numpy $out/lib/python${python.pythonVersion}/site-packages/
    chmod -R u+w $out/lib/python${python.pythonVersion}/site-packages/numpy

    # Create nvblas.conf
    cat > $out/etc/nvblas.conf << EOF
# NVBLAS Configuration for NumPy CUDA acceleration
# Auto-generated for CUDA 13.0

# CPU BLAS fallback library (required) - OpenBLAS
NVBLAS_CPU_BLAS_LIB ${openblas}/lib/libopenblas.so

# Use all available GPUs
NVBLAS_GPU_LIST ALL

# Tile dimension for matrix partitioning
NVBLAS_TILE_DIM 4096

# Enable memory pinning for faster CPU-GPU transfers
NVBLAS_AUTOPIN_MEM_ENABLED

# Enable logging for debugging (uncomment to enable)
# NVBLAS_LOGFILE /tmp/nvblas.log
EOF

    # Patch NumPy libraries to add NVBLAS to RPATH
    # This allows the dynamic linker to find NVBLAS when LD_PRELOAD is set
    echo "=== Patching NumPy libraries for NVBLAS ==="

    NUMPY_DIR=$out/lib/python${python.pythonVersion}/site-packages/numpy
    CUDA_RPATH="${libcublas_lib}/lib:${cuda_cudart}/lib"

    # Add CUDA libraries to RPATH of all NumPy .so files
    find "$NUMPY_DIR" -name "*.so" -type f | while read lib; do
      OLD_RPATH=$(patchelf --print-rpath "$lib" 2>/dev/null || echo "")
      if [ -n "$OLD_RPATH" ]; then
        NEW_RPATH="$CUDA_RPATH:$OLD_RPATH"
      else
        NEW_RPATH="$CUDA_RPATH"
      fi
      patchelf --set-rpath "$NEW_RPATH" "$lib" 2>/dev/null || true
    done

    echo "=== Patching complete ==="

    # Create Python wrapper with LD_PRELOAD for NVBLAS
    # The key insight: LD_PRELOAD with NVBLAS works when CUDA libs are in RPATH
    makeWrapper ${python}/bin/python3 $out/bin/python-cuda \
      --set NVBLAS_CONFIG_FILE $out/etc/nvblas.conf \
      --set LD_PRELOAD "${libcublas_lib}/lib/libnvblas.so" \
      --prefix PYTHONPATH : "$out/lib/python${python.pythonVersion}/site-packages" \
      --prefix LD_LIBRARY_PATH : "${libcublas_lib}/lib:${cuda_cudart}/lib:${openblas}/lib"

    # Create helper script
    cat > $out/bin/numpy-cuda-run << 'SCRIPT'
#!/usr/bin/env bash
# Run Python with NumPy CUDA acceleration via NVBLAS
export NVBLAS_CONFIG_FILE="@out@/etc/nvblas.conf"
export LD_PRELOAD="@libcublas@/lib/libnvblas.so"
export LD_LIBRARY_PATH="@libcublas@/lib:@cudart@/lib:@openblas@/lib:''${LD_LIBRARY_PATH:-}"
export PYTHONPATH="@out@/lib/python@pyver@/site-packages:''${PYTHONPATH:-}"
exec python3 "''$@"
SCRIPT

    substituteInPlace $out/bin/numpy-cuda-run \
      --replace "@out@" "$out" \
      --replace "@libcublas@" "${libcublas_lib}" \
      --replace "@cudart@" "${cuda_cudart}" \
      --replace "@openblas@" "${openblas}" \
      --replace "@pyver@" "${python.pythonVersion}"
    chmod +x $out/bin/numpy-cuda-run

    # Create environment setup script
    cat > $out/bin/numpy-cuda-env << 'ENVSCRIPT'
# Source this file to enable NumPy CUDA acceleration
export NVBLAS_CONFIG_FILE="@out@/etc/nvblas.conf"
export LD_PRELOAD="@libcublas@/lib/libnvblas.so"
export LD_LIBRARY_PATH="@libcublas@/lib:@cudart@/lib:@openblas@/lib:''${LD_LIBRARY_PATH:-}"
export PYTHONPATH="@out@/lib/python@pyver@/site-packages:''${PYTHONPATH:-}"
echo "NumPy CUDA acceleration enabled (NVBLAS with CUDA 13.0)"
ENVSCRIPT

    substituteInPlace $out/bin/numpy-cuda-env \
      --replace "@out@" "$out" \
      --replace "@libcublas@" "${libcublas_lib}" \
      --replace "@cudart@" "${cuda_cudart}" \
      --replace "@openblas@" "${openblas}" \
      --replace "@pyver@" "${python.pythonVersion}"
  '';

  meta = with nixpkgs_pinned.lib; {
    description = "NumPy with CUDA 13.0 NVBLAS acceleration for GPU-accelerated linear algebra";
    longDescription = ''
      NumPy package with NVIDIA NVBLAS for GPU-accelerated Level-3 BLAS operations.
      Uses LD_PRELOAD to intercept BLAS calls and route them to cuBLAS on the GPU.
      OpenBLAS is used as fallback for non-GPU-accelerated operations.

      Accelerated operations (Level-3 BLAS):
      - gemm (matrix multiplication)
      - syrk/herk (symmetric/Hermitian rank-k updates)
      - trsm (triangular solve)
      - trmm (triangular matrix multiply)
      - symm/hemm (symmetric/Hermitian matrix multiply)

      Usage:
      - python-cuda: Python with NVBLAS pre-loaded
      - numpy-cuda-run: Run scripts with NVBLAS
      - source numpy-cuda-env: Enable in current shell

      Requirements:
      - NVIDIA GPU with CUDA 13.0 support
      - NVIDIA driver 580+
    '';
    platforms = [ "x86_64-linux" ];
    license = licenses.bsd3;
  };
}
