#!/usr/bin/env python3
"""
Test script for NumPy with CUDA 13.0 NVBLAS acceleration.

Usage:
    ./result-numpy-cuda13/bin/numpy-cuda-run test_numpy_cuda.py

This script tests:
1. NumPy import and basic functionality
2. BLAS-accelerated matrix operations
3. Performance comparison for large matrices
"""

import numpy as np
import time
import os

def print_header(msg):
    print(f"\n{'='*60}")
    print(f"  {msg}")
    print(f"{'='*60}")

def test_numpy_basic():
    """Test basic NumPy functionality"""
    print_header("Basic NumPy Test")

    print(f"NumPy version: {np.__version__}")
    print(f"NumPy location: {np.__file__}")

    # Check BLAS info
    print("\nBLAS configuration:")
    try:
        config = np.show_config(mode='dicts')
        if 'Build Dependencies' in config:
            blas_info = config.get('Build Dependencies', {}).get('blas', {})
            print(f"  BLAS: {blas_info}")
    except:
        print("  (Could not retrieve detailed config)")

    # Simple operations
    a = np.array([1, 2, 3])
    b = np.array([4, 5, 6])
    print(f"\nBasic dot product: {np.dot(a, b)}")

    return True

def test_matrix_multiply(size=1000, iterations=3):
    """Test matrix multiplication (uses BLAS gemm)"""
    print_header(f"Matrix Multiplication Test ({size}x{size})")

    # Create random matrices
    A = np.random.rand(size, size).astype(np.float64)
    B = np.random.rand(size, size).astype(np.float64)

    # Warm-up
    _ = np.dot(A, B)

    # Timed runs
    times = []
    for i in range(iterations):
        start = time.perf_counter()
        C = np.dot(A, B)
        elapsed = time.perf_counter() - start
        times.append(elapsed)
        print(f"  Iteration {i+1}: {elapsed:.4f}s")

    avg_time = sum(times) / len(times)
    gflops = (2 * size**3) / (avg_time * 1e9)

    print(f"\nAverage time: {avg_time:.4f}s")
    print(f"Performance: {gflops:.2f} GFLOPS")
    print(f"Result shape: {C.shape}, checksum: {C.sum():.6f}")

    return avg_time, gflops

def test_large_matrix(size=4000):
    """Test with larger matrix to trigger GPU offload"""
    print_header(f"Large Matrix Test ({size}x{size})")
    print("(NVBLAS offloads to GPU for large matrices)")

    A = np.random.rand(size, size).astype(np.float64)
    B = np.random.rand(size, size).astype(np.float64)

    # Warm-up
    _ = np.dot(A[:100, :100], B[:100, :100])

    start = time.perf_counter()
    C = np.dot(A, B)
    elapsed = time.perf_counter() - start

    gflops = (2 * size**3) / (elapsed * 1e9)

    print(f"Time: {elapsed:.4f}s")
    print(f"Performance: {gflops:.2f} GFLOPS")
    print(f"Result checksum: {C.sum():.6f}")

    return elapsed, gflops

def check_nvblas_active():
    """Check if NVBLAS is loaded"""
    print_header("NVBLAS Status")

    nvblas_config = os.environ.get('NVBLAS_CONFIG_FILE', 'Not set')
    ld_preload = os.environ.get('LD_PRELOAD', 'Not set')

    print(f"NVBLAS_CONFIG_FILE: {nvblas_config}")
    print(f"LD_PRELOAD: {ld_preload}")

    if 'libnvblas' in ld_preload:
        print("\n✓ NVBLAS appears to be loaded via LD_PRELOAD")
        return True
    else:
        print("\n✗ NVBLAS does not appear to be loaded")
        print("  Run with: ./result-numpy-cuda13/bin/numpy-cuda-run test_numpy_cuda.py")
        return False

def main():
    print("\n" + "="*60)
    print("  NumPy + CUDA 13.0 NVBLAS Acceleration Test")
    print("="*60)

    nvblas_active = check_nvblas_active()
    test_numpy_basic()

    # Run matrix tests
    test_matrix_multiply(size=1000)
    test_matrix_multiply(size=2000)

    if nvblas_active:
        # Only run large test if NVBLAS is active (requires GPU)
        try:
            test_large_matrix(size=4000)
        except Exception as e:
            print(f"\nLarge matrix test failed (may need GPU): {e}")

    print_header("Test Complete")
    if nvblas_active:
        print("NVBLAS is active - large BLAS operations should use GPU")
    else:
        print("Running in CPU-only mode")

if __name__ == "__main__":
    main()
