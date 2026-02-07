# NumPy with CUDA 13.0 NVBLAS acceleration
# Package name: numpy-<version>-cuda13_0-python313-nvblas
#
# This package provides NumPy with GPU-accelerated BLAS via NVIDIA's NVBLAS library.
# NVBLAS intercepts Level-3 BLAS calls and routes them to cuBLAS on the GPU.
# Other BLAS operations use OpenBLAS as fallback.
#
# Strategy: Build a CBLAS wrapper library that calls external Fortran BLAS symbols.
# When NVBLAS is preloaded, it provides those Fortran symbols and GPU-accelerates them.
# Patch NumPy to use our wrapper instead of the bundled CBLAS.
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

  # OpenBLAS for CPU fallback (provides Fortran BLAS symbols)
  openblas = nixpkgs_pinned.openblas;

  # The original blas-3 package that NumPy uses
  blas = nixpkgs_pinned.blas;

  # Version string without dots
  numpyVersionShort = builtins.replaceStrings ["."] [""] numpy.version;

  # CBLAS wrapper source file
  cblasWrapperSrc = ./cblas_nvblas_wrapper.c;

in nixpkgs_pinned.stdenv.mkDerivation rec {
  pname = "numpy-${numpyVersionShort}-cuda13_0-python313-nvblas";
  version = numpy.version;

  dontUnpack = true;

  nativeBuildInputs = [
    nixpkgs_pinned.makeWrapper
    nixpkgs_pinned.patchelf
    nixpkgs_pinned.gcc
  ];

  buildInputs = [
    numpy
    libcublas_lib
    cuda_cudart
    openblas
    blas
    python
  ];

  # Disable automatic RPATH shrinking - we need to keep the paths we set
  dontPatchELF = true;

  buildPhase = ''
    echo "=== Building CBLAS-to-NVBLAS wrapper library ==="

    # Compile the CBLAS wrapper
    # The wrapper exports CBLAS symbols (cblas_dgemm, etc.) but calls
    # external Fortran BLAS symbols (dgemm_, etc.)
    # These external symbols will be resolved at runtime from:
    # 1. LD_PRELOAD (NVBLAS for Level-3 GPU acceleration)
    # 2. OpenBLAS (CPU fallback for all operations)

    # Link against OpenBLAS to resolve Fortran BLAS symbols
    # Level-3 BLAS (dgemm_, sgemm_, etc.) will be intercepted by NVBLAS via LD_PRELOAD
    # Level-1/2 BLAS (sgemv_, saxpy_, etc.) will use OpenBLAS directly
    gcc -shared -fPIC -O3 \
      -o libcblas_nvblas.so \
      ${cblasWrapperSrc} \
      -L${openblas}/lib -lopenblas \
      -Wl,--no-as-needed \
      -Wl,-soname,libcblas.so.3 \
      -Wl,-rpath,${openblas}/lib

    echo "=== Wrapper library built ==="
  '';

  installPhase = ''
    # Create output directories
    mkdir -p $out/bin
    mkdir -p $out/etc
    mkdir -p $out/lib
    mkdir -p $out/lib/python${python.pythonVersion}/site-packages

    # Install our CBLAS wrapper library
    cp libcblas_nvblas.so $out/lib/libcblas.so.3
    ln -s libcblas.so.3 $out/lib/libcblas.so
    # Also provide libblas.so.3 symlink since NumPy links against that
    ln -s libcblas.so.3 $out/lib/libblas.so.3
    ln -s libcblas.so.3 $out/lib/libblas.so

    # Copy NumPy so we can patch it
    cp -r ${numpy}/${python.sitePackages}/numpy $out/lib/python${python.pythonVersion}/site-packages/
    chmod -R u+w $out/lib/python${python.pythonVersion}/site-packages/numpy

    # Create nvblas.conf
    cat > $out/etc/nvblas.conf << EOF
# NVBLAS Configuration for NumPy CUDA acceleration
# Auto-generated for CUDA 13.0

# CPU BLAS fallback library (required) - OpenBLAS
# This provides Fortran BLAS symbols for operations NVBLAS doesn't handle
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

    # Patch NumPy libraries to use our CBLAS wrapper
    echo "=== Patching NumPy libraries ==="

    NUMPY_DIR=$out/lib/python${python.pythonVersion}/site-packages/numpy

    # The RPATH needs to include:
    # 1. Our lib dir (for libcblas.so.3/libblas.so.3 - our CBLAS wrapper)
    # 2. OpenBLAS (for Fortran BLAS fallback symbols at runtime)
    # 3. CUDA libraries (for NVBLAS/cuBLAS at runtime)
    # 4. Original dependencies
    OUR_RPATH="$out/lib:${openblas}/lib:${libcublas_lib}/lib:${cuda_cudart}/lib"

    # Patch all NumPy .so files
    find "$NUMPY_DIR" -name "*.so" -type f | while read lib; do
      # Get original RPATH, but filter out the old blas-3 path
      OLD_RPATH=$(patchelf --print-rpath "$lib" 2>/dev/null || echo "")

      # Remove the old blas-3 path from RPATH (we're replacing it with our wrapper)
      FILTERED_RPATH=$(echo "$OLD_RPATH" | tr ':' '\n' | grep -v "blas-3" | tr '\n' ':' | sed 's/:$//')

      if [ -n "$FILTERED_RPATH" ]; then
        NEW_RPATH="$OUR_RPATH:$FILTERED_RPATH"
      else
        NEW_RPATH="$OUR_RPATH"
      fi

      echo "Patching: $lib"
      patchelf --set-rpath "$NEW_RPATH" "$lib" 2>/dev/null || true
    done

    echo "=== Patching complete ==="

    # Create Python wrapper with LD_PRELOAD for NVBLAS
    # NVBLAS is preloaded to intercept Fortran BLAS calls from our wrapper
    makeWrapper ${python}/bin/python3 $out/bin/python-cuda \
      --set NVBLAS_CONFIG_FILE $out/etc/nvblas.conf \
      --set LD_PRELOAD "${libcublas_lib}/lib/libnvblas.so" \
      --prefix PYTHONPATH : "$out/lib/python${python.pythonVersion}/site-packages" \
      --prefix LD_LIBRARY_PATH : "$out/lib:${libcublas_lib}/lib:${cuda_cudart}/lib:${openblas}/lib"

    # Create helper script
    cat > $out/bin/numpy-cuda-run << 'SCRIPT'
#!/usr/bin/env bash
# Run Python with NumPy CUDA acceleration via NVBLAS
export NVBLAS_CONFIG_FILE="@out@/etc/nvblas.conf"
export LD_PRELOAD="@libcublas@/lib/libnvblas.so"
export LD_LIBRARY_PATH="@out@/lib:@libcublas@/lib:@cudart@/lib:@openblas@/lib:''${LD_LIBRARY_PATH:-}"
export PYTHONPATH="@out@/lib/python@pyver@/site-packages:''${PYTHONPATH:-}"
exec python3 "''$@"
SCRIPT

    substituteInPlace $out/bin/numpy-cuda-run \
      --replace-warn "@out@" "$out" \
      --replace-warn "@libcublas@" "${libcublas_lib}" \
      --replace-warn "@cudart@" "${cuda_cudart}" \
      --replace-warn "@openblas@" "${openblas}" \
      --replace-warn "@pyver@" "${python.pythonVersion}"
    chmod +x $out/bin/numpy-cuda-run

    # Create environment setup script
    cat > $out/bin/numpy-cuda-env << 'ENVSCRIPT'
# Source this file to enable NumPy CUDA acceleration
export NVBLAS_CONFIG_FILE="@out@/etc/nvblas.conf"
export LD_PRELOAD="@libcublas@/lib/libnvblas.so"
export LD_LIBRARY_PATH="@out@/lib:@libcublas@/lib:@cudart@/lib:@openblas@/lib:''${LD_LIBRARY_PATH:-}"
export PYTHONPATH="@out@/lib/python@pyver@/site-packages:''${PYTHONPATH:-}"
echo "NumPy CUDA acceleration enabled (NVBLAS with CUDA 13.0)"
ENVSCRIPT

    substituteInPlace $out/bin/numpy-cuda-env \
      --replace-warn "@out@" "$out" \
      --replace-warn "@libcublas@" "${libcublas_lib}" \
      --replace-warn "@cudart@" "${cuda_cudart}" \
      --replace-warn "@openblas@" "${openblas}" \
      --replace-warn "@pyver@" "${python.pythonVersion}"

    # Verify the wrapper was built correctly
    echo "=== Verifying wrapper library ==="
    echo "Exported CBLAS symbols:"
    nm -D $out/lib/libcblas.so.3 | grep -E "^[0-9a-f]+ T cblas_" | head -5
    echo ""
    echo "Undefined Fortran BLAS symbols (will be resolved at runtime):"
    nm -D $out/lib/libcblas.so.3 | grep -E "^[[:space:]]+U [sdcz]gemm_" | head -5
  '';

  meta = with nixpkgs_pinned.lib; {
    description = "NumPy with CUDA 13.0 NVBLAS acceleration for GPU-accelerated linear algebra";
    longDescription = ''
      NumPy package with NVIDIA NVBLAS for GPU-accelerated Level-3 BLAS operations.

      Uses a custom CBLAS wrapper that calls external Fortran BLAS symbols.
      When NVBLAS is loaded via LD_PRELOAD, it intercepts those Fortran BLAS
      calls and routes Level-3 operations to cuBLAS on the GPU.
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
