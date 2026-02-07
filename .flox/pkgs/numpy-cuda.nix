# NumPy with CUDA 13.0 NVBLAS acceleration
# Package name: numpy-<version>-cuda13_0-python313-nvblas
#
# This package provides NumPy with GPU-accelerated BLAS via NVIDIA's NVBLAS library.
# Unlike LD_PRELOAD approach, this patches NumPy's libraries to link directly to NVBLAS.
#
# Usage:
#   - Import numpy normally: `import numpy as np`
#   - BLAS operations automatically use NVBLAS -> cuBLAS on GPU
#
# Target: CUDA 13.0 (Blackwell SM120 compatible)
# Naming convention: numpy-<version>-cuda<cudaver>-python<pyver>-nvblas

{ pkgs ? import <nixpkgs> {} }:

let
  # Pin nixpkgs with CUDA 13.0 support
  # Using same pin as PyTorch 2.10.0 build for consistency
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

      # Overlay 2: Patch MAGMA for CUDA 13.0 compatibility (for scipy/other deps)
      # Fixes: 'struct cudaDeviceProp' has no member named 'clockRate'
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

  # Access the lib output of libcublas (contains libnvblas.so)
  # Note: libcublas has split outputs, cuda_cudart does not
  libcublas_lib = cudaPackages.libcublas.lib;
  cuda_cudart = cudaPackages.cuda_cudart;

  # Base NumPy from pinned nixpkgs (Python 3.13)
  python = nixpkgs_pinned.python313;
  numpy = python.pkgs.numpy;

  # CPU BLAS library for fallback (OpenBLAS)
  openblas = nixpkgs_pinned.openblas;

  # Version string without dots (e.g., "2.3.4" -> "234")
  numpyVersionShort = builtins.replaceStrings ["."] [""] numpy.version;

in nixpkgs_pinned.stdenv.mkDerivation rec {
  pname = "numpy-${numpyVersionShort}-cuda13_0-python313-nvblas";
  version = numpy.version;

  # No source - we're patching existing packages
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
    python
  ];

  installPhase = ''
    # Create output directories
    mkdir -p $out/bin
    mkdir -p $out/etc
    mkdir -p $out/lib/python${python.pythonVersion}/site-packages
    mkdir -p $out/lib/blas

    # Copy NumPy (not symlink) so we can patch it
    cp -r ${numpy}/${python.sitePackages}/numpy $out/lib/python${python.pythonVersion}/site-packages/
    chmod -R u+w $out/lib/python${python.pythonVersion}/site-packages/numpy

    # Create a libblas.so.3 symlink that points to libnvblas.so
    # This allows us to use --set-rpath instead of --replace-needed
    ln -s ${libcublas_lib}/lib/libnvblas.so $out/lib/blas/libblas.so.3
    ln -s ${libcublas_lib}/lib/libnvblas.so $out/lib/blas/libblas.so

    # Create nvblas.conf
    cat > $out/etc/nvblas.conf << EOF
# NVBLAS Configuration for NumPy CUDA acceleration
# Auto-generated for CUDA 13.0

# CPU BLAS fallback library (required)
NVBLAS_CPU_BLAS_LIB ${openblas}/lib/libopenblas.so

# Use all available GPUs
NVBLAS_GPU_LIST ALL

# Tile dimension for matrix partitioning (default: 2048)
# Larger values = fewer GPU calls but more memory per call
NVBLAS_TILE_DIM 4096

# Enable memory pinning for faster CPU-GPU transfers
NVBLAS_AUTOPIN_MEM_ENABLED

# Log file (uncomment to enable logging)
# NVBLAS_LOGFILE /tmp/nvblas.log
EOF

    # Patch NumPy libraries to use our NVBLAS wrapper
    echo "=== Patching NumPy libraries for NVBLAS ==="

    NUMPY_DIR=$out/lib/python${python.pythonVersion}/site-packages/numpy
    NVBLAS_RPATH="$out/lib/blas:${libcublas_lib}/lib:${cuda_cudart}/lib:${openblas}/lib"

    # Libraries that need patching (they link to libblas.so.3)
    LIBS_TO_PATCH=(
      "$NUMPY_DIR/_core/_multiarray_umath.cpython-313-x86_64-linux-gnu.so"
      "$NUMPY_DIR/linalg/_umath_linalg.cpython-313-x86_64-linux-gnu.so"
      "$NUMPY_DIR/linalg/lapack_lite.cpython-313-x86_64-linux-gnu.so"
    )

    for lib in "''${LIBS_TO_PATCH[@]}"; do
      if [ -f "$lib" ]; then
        echo "Patching: $(basename $lib)"

        # Get current RPATH
        OLD_RPATH=$(patchelf --print-rpath "$lib" 2>/dev/null || echo "")
        echo "  Old RPATH: $OLD_RPATH"

        # Prepend our NVBLAS path to RPATH (so it's found first)
        NEW_RPATH="$NVBLAS_RPATH:$OLD_RPATH"
        patchelf --set-rpath "$NEW_RPATH" "$lib"

        # Verify
        FINAL_RPATH=$(patchelf --print-rpath "$lib")
        echo "  New RPATH: $FINAL_RPATH"
      else
        echo "WARNING: $lib not found"
      fi
    done

    echo "=== Patching complete ==="

    # Create Python wrapper that sets up environment
    makeWrapper ${python}/bin/python3 $out/bin/python-cuda \
      --set NVBLAS_CONFIG_FILE $out/etc/nvblas.conf \
      --prefix PYTHONPATH : "$out/lib/python${python.pythonVersion}/site-packages" \
      --prefix LD_LIBRARY_PATH : "$out/lib/blas:${libcublas_lib}/lib:${cuda_cudart}/lib:${openblas}/lib"

    # Create a helper script for running any Python script with NVBLAS
    cat > $out/bin/numpy-cuda-run << 'SCRIPT'
#!/usr/bin/env bash
# Run Python with NumPy CUDA acceleration via NVBLAS
export NVBLAS_CONFIG_FILE="@out@/etc/nvblas.conf"
export LD_LIBRARY_PATH="@out@/lib/blas:@libcublas@/lib:@cudart@/lib:@openblas@/lib:''${LD_LIBRARY_PATH:-}"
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

    # Create environment setup script for sourcing
    cat > $out/bin/numpy-cuda-env << 'ENVSCRIPT'
# Source this file to enable NumPy CUDA acceleration in current shell
# Usage: source numpy-cuda-env
export NVBLAS_CONFIG_FILE="@out@/etc/nvblas.conf"
export LD_LIBRARY_PATH="@out@/lib/blas:@libcublas@/lib:@cudart@/lib:@openblas@/lib:''${LD_LIBRARY_PATH:-}"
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
      NumPy package patched to use NVIDIA's NVBLAS library for GPU-accelerated
      BLAS operations. NumPy libraries are patched at build time to link against
      NVBLAS instead of the default BLAS, ensuring GPU acceleration works without
      LD_PRELOAD workarounds.

      Accelerated operations include:
      - Matrix multiplication (gemm)
      - Symmetric/Hermitian rank-k updates (syrk, herk)
      - Triangular solves (trsm)
      - Triangular matrix multiplication (trmm)
      - Symmetric/Hermitian matrix multiplication (symm, hemm)

      Usage:
      - python-cuda: Python interpreter with NVBLAS environment
      - numpy-cuda-run: Run any Python script with NVBLAS enabled
      - source numpy-cuda-env: Enable NVBLAS in current shell

      Requirements:
      - NVIDIA GPU with CUDA 13.0 support
      - NVIDIA driver 580+
    '';
    platforms = [ "x86_64-linux" ];
    license = licenses.bsd3;
  };
}
