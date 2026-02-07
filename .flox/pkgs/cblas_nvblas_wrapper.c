/*
 * CBLAS to Fortran BLAS Wrapper for NVBLAS Interception
 *
 * This library exports CBLAS symbols (cblas_dgemm, etc.) but calls
 * external Fortran BLAS symbols (dgemm_, etc.). When NVBLAS is loaded
 * via LD_PRELOAD, it intercepts the Fortran BLAS calls for Level-3 operations.
 *
 * Non-Level-3 operations fall through to OpenBLAS (specified in nvblas.conf).
 *
 * IMPORTANT: This wrapper uses ILP64 (64-bit integers) to match nixpkgs OpenBLAS.
 */

#include <stddef.h>
#include <stdint.h>

/* BLAS integer type - ILP64 uses 64-bit integers */
typedef int64_t blasint;

/* CBLAS enums */
typedef enum { CblasRowMajor = 101, CblasColMajor = 102 } CBLAS_ORDER;
typedef enum { CblasNoTrans = 111, CblasTrans = 112, CblasConjTrans = 113 } CBLAS_TRANSPOSE;
typedef enum { CblasUpper = 121, CblasLower = 122 } CBLAS_UPLO;
typedef enum { CblasNonUnit = 131, CblasUnit = 132 } CBLAS_DIAG;
typedef enum { CblasLeft = 141, CblasRight = 142 } CBLAS_SIDE;

/* Complex types */
typedef struct { float real; float imag; } complex_float;
typedef struct { double real; double imag; } complex_double;

/* External Fortran BLAS declarations (ILP64 - 64-bit integers) */
extern void dgemm_(const char*, const char*, const blasint*, const blasint*, const blasint*,
                   const double*, const double*, const blasint*, const double*, const blasint*,
                   const double*, double*, const blasint*);
extern void sgemm_(const char*, const char*, const blasint*, const blasint*, const blasint*,
                   const float*, const float*, const blasint*, const float*, const blasint*,
                   const float*, float*, const blasint*);
extern void cgemm_(const char*, const char*, const blasint*, const blasint*, const blasint*,
                   const complex_float*, const complex_float*, const blasint*,
                   const complex_float*, const blasint*,
                   const complex_float*, complex_float*, const blasint*);
extern void zgemm_(const char*, const char*, const blasint*, const blasint*, const blasint*,
                   const complex_double*, const complex_double*, const blasint*,
                   const complex_double*, const blasint*,
                   const complex_double*, complex_double*, const blasint*);

extern void dsyrk_(const char*, const char*, const blasint*, const blasint*,
                   const double*, const double*, const blasint*,
                   const double*, double*, const blasint*);
extern void ssyrk_(const char*, const char*, const blasint*, const blasint*,
                   const float*, const float*, const blasint*,
                   const float*, float*, const blasint*);
extern void csyrk_(const char*, const char*, const blasint*, const blasint*,
                   const complex_float*, const complex_float*, const blasint*,
                   const complex_float*, complex_float*, const blasint*);
extern void zsyrk_(const char*, const char*, const blasint*, const blasint*,
                   const complex_double*, const complex_double*, const blasint*,
                   const complex_double*, complex_double*, const blasint*);

extern void dtrsm_(const char*, const char*, const char*, const char*,
                   const blasint*, const blasint*, const double*, const double*, const blasint*,
                   double*, const blasint*);
extern void strsm_(const char*, const char*, const char*, const char*,
                   const blasint*, const blasint*, const float*, const float*, const blasint*,
                   float*, const blasint*);
extern void ctrsm_(const char*, const char*, const char*, const char*,
                   const blasint*, const blasint*, const complex_float*, const complex_float*, const blasint*,
                   complex_float*, const blasint*);
extern void ztrsm_(const char*, const char*, const char*, const char*,
                   const blasint*, const blasint*, const complex_double*, const complex_double*, const blasint*,
                   complex_double*, const blasint*);

extern void dsymm_(const char*, const char*, const blasint*, const blasint*,
                   const double*, const double*, const blasint*, const double*, const blasint*,
                   const double*, double*, const blasint*);
extern void ssymm_(const char*, const char*, const blasint*, const blasint*,
                   const float*, const float*, const blasint*, const float*, const blasint*,
                   const float*, float*, const blasint*);
extern void csymm_(const char*, const char*, const blasint*, const blasint*,
                   const complex_float*, const complex_float*, const blasint*,
                   const complex_float*, const blasint*,
                   const complex_float*, complex_float*, const blasint*);
extern void zsymm_(const char*, const char*, const blasint*, const blasint*,
                   const complex_double*, const complex_double*, const blasint*,
                   const complex_double*, const blasint*,
                   const complex_double*, complex_double*, const blasint*);

extern void chemm_(const char*, const char*, const blasint*, const blasint*,
                   const complex_float*, const complex_float*, const blasint*,
                   const complex_float*, const blasint*,
                   const complex_float*, complex_float*, const blasint*);
extern void zhemm_(const char*, const char*, const blasint*, const blasint*,
                   const complex_double*, const complex_double*, const blasint*,
                   const complex_double*, const blasint*,
                   const complex_double*, complex_double*, const blasint*);

extern void cherk_(const char*, const char*, const blasint*, const blasint*,
                   const float*, const complex_float*, const blasint*,
                   const float*, complex_float*, const blasint*);
extern void zherk_(const char*, const char*, const blasint*, const blasint*,
                   const double*, const complex_double*, const blasint*,
                   const double*, complex_double*, const blasint*);

extern void dtrmm_(const char*, const char*, const char*, const char*,
                   const blasint*, const blasint*, const double*, const double*, const blasint*,
                   double*, const blasint*);
extern void strmm_(const char*, const char*, const char*, const char*,
                   const blasint*, const blasint*, const float*, const float*, const blasint*,
                   float*, const blasint*);
extern void ctrmm_(const char*, const char*, const char*, const char*,
                   const blasint*, const blasint*, const complex_float*, const complex_float*, const blasint*,
                   complex_float*, const blasint*);
extern void ztrmm_(const char*, const char*, const char*, const char*,
                   const blasint*, const blasint*, const complex_double*, const complex_double*, const blasint*,
                   complex_double*, const blasint*);

/* Level 2 and Level 1 BLAS (not accelerated by NVBLAS, forwarded to CPU BLAS) */
extern void dgemv_(const char*, const blasint*, const blasint*, const double*, const double*, const blasint*,
                   const double*, const blasint*, const double*, double*, const blasint*);
extern void sgemv_(const char*, const blasint*, const blasint*, const float*, const float*, const blasint*,
                   const float*, const blasint*, const float*, float*, const blasint*);
extern void cgemv_(const char*, const blasint*, const blasint*, const complex_float*, const complex_float*, const blasint*,
                   const complex_float*, const blasint*, const complex_float*, complex_float*, const blasint*);
extern void zgemv_(const char*, const blasint*, const blasint*, const complex_double*, const complex_double*, const blasint*,
                   const complex_double*, const blasint*, const complex_double*, complex_double*, const blasint*);

extern void daxpy_(const blasint*, const double*, const double*, const blasint*, double*, const blasint*);
extern void saxpy_(const blasint*, const float*, const float*, const blasint*, float*, const blasint*);
extern void caxpy_(const blasint*, const complex_float*, const complex_float*, const blasint*, complex_float*, const blasint*);
extern void zaxpy_(const blasint*, const complex_double*, const complex_double*, const blasint*, complex_double*, const blasint*);

extern double ddot_(const blasint*, const double*, const blasint*, const double*, const blasint*);
extern float sdot_(const blasint*, const float*, const blasint*, const float*, const blasint*);
extern void cdotc_(complex_float*, const blasint*, const complex_float*, const blasint*, const complex_float*, const blasint*);
extern void cdotu_(complex_float*, const blasint*, const complex_float*, const blasint*, const complex_float*, const blasint*);
extern void zdotc_(complex_double*, const blasint*, const complex_double*, const blasint*, const complex_double*, const blasint*);
extern void zdotu_(complex_double*, const blasint*, const complex_double*, const blasint*, const complex_double*, const blasint*);

/* Helper to convert CBLAS transpose to Fortran char */
static char trans_to_char(CBLAS_TRANSPOSE trans) {
    switch (trans) {
        case CblasNoTrans: return 'N';
        case CblasTrans: return 'T';
        case CblasConjTrans: return 'C';
        default: return 'N';
    }
}

static char uplo_to_char(CBLAS_UPLO uplo) {
    return (uplo == CblasUpper) ? 'U' : 'L';
}

static char side_to_char(CBLAS_SIDE side) {
    return (side == CblasLeft) ? 'L' : 'R';
}

static char diag_to_char(CBLAS_DIAG diag) {
    return (diag == CblasNonUnit) ? 'N' : 'U';
}

/* ============================================================
 * CBLAS Level 3: GEMM (General Matrix Multiply)
 * These are the most important for GPU acceleration
 * ============================================================ */

void cblas_dgemm(CBLAS_ORDER order, CBLAS_TRANSPOSE transA, CBLAS_TRANSPOSE transB,
                 int M, int N, int K,
                 double alpha, const double* A, int lda,
                 const double* B, int ldb,
                 double beta, double* C, int ldc) {
    char ta, tb;
    blasint m64 = M, n64 = N, k64 = K, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        ta = trans_to_char(transB);
        tb = trans_to_char(transA);
        dgemm_(&ta, &tb, &n64, &m64, &k64, &alpha, B, &ldb64, A, &lda64, &beta, C, &ldc64);
    } else {
        ta = trans_to_char(transA);
        tb = trans_to_char(transB);
        dgemm_(&ta, &tb, &m64, &n64, &k64, &alpha, A, &lda64, B, &ldb64, &beta, C, &ldc64);
    }
}

void cblas_sgemm(CBLAS_ORDER order, CBLAS_TRANSPOSE transA, CBLAS_TRANSPOSE transB,
                 int M, int N, int K,
                 float alpha, const float* A, int lda,
                 const float* B, int ldb,
                 float beta, float* C, int ldc) {
    char ta, tb;
    blasint m64 = M, n64 = N, k64 = K, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        ta = trans_to_char(transB);
        tb = trans_to_char(transA);
        sgemm_(&ta, &tb, &n64, &m64, &k64, &alpha, B, &ldb64, A, &lda64, &beta, C, &ldc64);
    } else {
        ta = trans_to_char(transA);
        tb = trans_to_char(transB);
        sgemm_(&ta, &tb, &m64, &n64, &k64, &alpha, A, &lda64, B, &ldb64, &beta, C, &ldc64);
    }
}

void cblas_cgemm(CBLAS_ORDER order, CBLAS_TRANSPOSE transA, CBLAS_TRANSPOSE transB,
                 int M, int N, int K,
                 const void* alpha, const void* A, int lda,
                 const void* B, int ldb,
                 const void* beta, void* C, int ldc) {
    char ta, tb;
    blasint m64 = M, n64 = N, k64 = K, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        ta = trans_to_char(transB);
        tb = trans_to_char(transA);
        cgemm_(&ta, &tb, &n64, &m64, &k64, alpha, B, &ldb64, A, &lda64, beta, C, &ldc64);
    } else {
        ta = trans_to_char(transA);
        tb = trans_to_char(transB);
        cgemm_(&ta, &tb, &m64, &n64, &k64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    }
}

void cblas_zgemm(CBLAS_ORDER order, CBLAS_TRANSPOSE transA, CBLAS_TRANSPOSE transB,
                 int M, int N, int K,
                 const void* alpha, const void* A, int lda,
                 const void* B, int ldb,
                 const void* beta, void* C, int ldc) {
    char ta, tb;
    blasint m64 = M, n64 = N, k64 = K, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        ta = trans_to_char(transB);
        tb = trans_to_char(transA);
        zgemm_(&ta, &tb, &n64, &m64, &k64, alpha, B, &ldb64, A, &lda64, beta, C, &ldc64);
    } else {
        ta = trans_to_char(transA);
        tb = trans_to_char(transB);
        zgemm_(&ta, &tb, &m64, &n64, &k64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    }
}

/* ============================================================
 * CBLAS Level 3: SYRK (Symmetric Rank-K Update)
 * ============================================================ */

void cblas_dsyrk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, double alpha, const double* A, int lda,
                 double beta, double* C, int ldc) {
    char u, t;
    blasint n64 = N, k64 = K, lda64 = lda, ldc64 = ldc;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'T' : 'N';
        dsyrk_(&u, &t, &n64, &k64, &alpha, A, &lda64, &beta, C, &ldc64);
    } else {
        u = uplo_to_char(uplo);
        t = trans_to_char(trans);
        dsyrk_(&u, &t, &n64, &k64, &alpha, A, &lda64, &beta, C, &ldc64);
    }
}

void cblas_ssyrk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, float alpha, const float* A, int lda,
                 float beta, float* C, int ldc) {
    char u, t;
    blasint n64 = N, k64 = K, lda64 = lda, ldc64 = ldc;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'T' : 'N';
        ssyrk_(&u, &t, &n64, &k64, &alpha, A, &lda64, &beta, C, &ldc64);
    } else {
        u = uplo_to_char(uplo);
        t = trans_to_char(trans);
        ssyrk_(&u, &t, &n64, &k64, &alpha, A, &lda64, &beta, C, &ldc64);
    }
}

void cblas_csyrk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, const void* alpha, const void* A, int lda,
                 const void* beta, void* C, int ldc) {
    char u, t;
    blasint n64 = N, k64 = K, lda64 = lda, ldc64 = ldc;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'T' : 'N';
        csyrk_(&u, &t, &n64, &k64, alpha, A, &lda64, beta, C, &ldc64);
    } else {
        u = uplo_to_char(uplo);
        t = trans_to_char(trans);
        csyrk_(&u, &t, &n64, &k64, alpha, A, &lda64, beta, C, &ldc64);
    }
}

void cblas_zsyrk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, const void* alpha, const void* A, int lda,
                 const void* beta, void* C, int ldc) {
    char u, t;
    blasint n64 = N, k64 = K, lda64 = lda, ldc64 = ldc;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'T' : 'N';
        zsyrk_(&u, &t, &n64, &k64, alpha, A, &lda64, beta, C, &ldc64);
    } else {
        u = uplo_to_char(uplo);
        t = trans_to_char(trans);
        zsyrk_(&u, &t, &n64, &k64, alpha, A, &lda64, beta, C, &ldc64);
    }
}

/* ============================================================
 * CBLAS Level 3: HERK (Hermitian Rank-K Update)
 * ============================================================ */

void cblas_cherk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, float alpha, const void* A, int lda,
                 float beta, void* C, int ldc) {
    char u, t;
    blasint n64 = N, k64 = K, lda64 = lda, ldc64 = ldc;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'C' : 'N';
        cherk_(&u, &t, &n64, &k64, &alpha, A, &lda64, &beta, C, &ldc64);
    } else {
        u = uplo_to_char(uplo);
        t = (trans == CblasConjTrans) ? 'C' : 'N';
        cherk_(&u, &t, &n64, &k64, &alpha, A, &lda64, &beta, C, &ldc64);
    }
}

void cblas_zherk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, double alpha, const void* A, int lda,
                 double beta, void* C, int ldc) {
    char u, t;
    blasint n64 = N, k64 = K, lda64 = lda, ldc64 = ldc;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'C' : 'N';
        zherk_(&u, &t, &n64, &k64, &alpha, A, &lda64, &beta, C, &ldc64);
    } else {
        u = uplo_to_char(uplo);
        t = (trans == CblasConjTrans) ? 'C' : 'N';
        zherk_(&u, &t, &n64, &k64, &alpha, A, &lda64, &beta, C, &ldc64);
    }
}

/* ============================================================
 * CBLAS Level 3: TRSM (Triangular Solve)
 * ============================================================ */

void cblas_dtrsm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, double alpha, const double* A, int lda,
                 double* B, int ldb) {
    char s, u, t, d;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        dtrsm_(&s, &u, &t, &d, &n64, &m64, &alpha, A, &lda64, B, &ldb64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        dtrsm_(&s, &u, &t, &d, &m64, &n64, &alpha, A, &lda64, B, &ldb64);
    }
}

void cblas_strsm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, float alpha, const float* A, int lda,
                 float* B, int ldb) {
    char s, u, t, d;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        strsm_(&s, &u, &t, &d, &n64, &m64, &alpha, A, &lda64, B, &ldb64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        strsm_(&s, &u, &t, &d, &m64, &n64, &alpha, A, &lda64, B, &ldb64);
    }
}

void cblas_ctrsm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, const void* alpha, const void* A, int lda,
                 void* B, int ldb) {
    char s, u, t, d;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ctrsm_(&s, &u, &t, &d, &n64, &m64, alpha, A, &lda64, B, &ldb64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ctrsm_(&s, &u, &t, &d, &m64, &n64, alpha, A, &lda64, B, &ldb64);
    }
}

void cblas_ztrsm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, const void* alpha, const void* A, int lda,
                 void* B, int ldb) {
    char s, u, t, d;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ztrsm_(&s, &u, &t, &d, &n64, &m64, alpha, A, &lda64, B, &ldb64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ztrsm_(&s, &u, &t, &d, &m64, &n64, alpha, A, &lda64, B, &ldb64);
    }
}

/* ============================================================
 * CBLAS Level 3: SYMM (Symmetric Matrix Multiply)
 * ============================================================ */

void cblas_dsymm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, double alpha, const double* A, int lda,
                 const double* B, int ldb, double beta, double* C, int ldc) {
    char s, u;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        dsymm_(&s, &u, &n64, &m64, &alpha, A, &lda64, B, &ldb64, &beta, C, &ldc64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        dsymm_(&s, &u, &m64, &n64, &alpha, A, &lda64, B, &ldb64, &beta, C, &ldc64);
    }
}

void cblas_ssymm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, float alpha, const float* A, int lda,
                 const float* B, int ldb, float beta, float* C, int ldc) {
    char s, u;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        ssymm_(&s, &u, &n64, &m64, &alpha, A, &lda64, B, &ldb64, &beta, C, &ldc64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        ssymm_(&s, &u, &m64, &n64, &alpha, A, &lda64, B, &ldb64, &beta, C, &ldc64);
    }
}

void cblas_csymm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* B, int ldb, const void* beta, void* C, int ldc) {
    char s, u;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        csymm_(&s, &u, &n64, &m64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        csymm_(&s, &u, &m64, &n64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    }
}

void cblas_zsymm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* B, int ldb, const void* beta, void* C, int ldc) {
    char s, u;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        zsymm_(&s, &u, &n64, &m64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        zsymm_(&s, &u, &m64, &n64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    }
}

/* ============================================================
 * CBLAS Level 3: HEMM (Hermitian Matrix Multiply)
 * ============================================================ */

void cblas_chemm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* B, int ldb, const void* beta, void* C, int ldc) {
    char s, u;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        chemm_(&s, &u, &n64, &m64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        chemm_(&s, &u, &m64, &n64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    }
}

void cblas_zhemm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* B, int ldb, const void* beta, void* C, int ldc) {
    char s, u;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb, ldc64 = ldc;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        zhemm_(&s, &u, &n64, &m64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        zhemm_(&s, &u, &m64, &n64, alpha, A, &lda64, B, &ldb64, beta, C, &ldc64);
    }
}

/* ============================================================
 * CBLAS Level 3: TRMM (Triangular Matrix Multiply)
 * ============================================================ */

void cblas_dtrmm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, double alpha, const double* A, int lda,
                 double* B, int ldb) {
    char s, u, t, d;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        dtrmm_(&s, &u, &t, &d, &n64, &m64, &alpha, A, &lda64, B, &ldb64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        dtrmm_(&s, &u, &t, &d, &m64, &n64, &alpha, A, &lda64, B, &ldb64);
    }
}

void cblas_strmm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, float alpha, const float* A, int lda,
                 float* B, int ldb) {
    char s, u, t, d;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        strmm_(&s, &u, &t, &d, &n64, &m64, &alpha, A, &lda64, B, &ldb64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        strmm_(&s, &u, &t, &d, &m64, &n64, &alpha, A, &lda64, B, &ldb64);
    }
}

void cblas_ctrmm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, const void* alpha, const void* A, int lda,
                 void* B, int ldb) {
    char s, u, t, d;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ctrmm_(&s, &u, &t, &d, &n64, &m64, alpha, A, &lda64, B, &ldb64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ctrmm_(&s, &u, &t, &d, &m64, &n64, alpha, A, &lda64, B, &ldb64);
    }
}

void cblas_ztrmm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, const void* alpha, const void* A, int lda,
                 void* B, int ldb) {
    char s, u, t, d;
    blasint m64 = M, n64 = N, lda64 = lda, ldb64 = ldb;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ztrmm_(&s, &u, &t, &d, &n64, &m64, alpha, A, &lda64, B, &ldb64);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ztrmm_(&s, &u, &t, &d, &m64, &n64, alpha, A, &lda64, B, &ldb64);
    }
}

/* ============================================================
 * CBLAS Level 2: GEMV (General Matrix-Vector Multiply)
 * Not accelerated by NVBLAS, forwarded to CPU BLAS
 * ============================================================ */

void cblas_dgemv(CBLAS_ORDER order, CBLAS_TRANSPOSE transA,
                 int M, int N, double alpha, const double* A, int lda,
                 const double* X, int incX, double beta, double* Y, int incY) {
    char t;
    blasint m64 = M, n64 = N, lda64 = lda, incx64 = incX, incy64 = incY;
    if (order == CblasRowMajor) {
        t = (transA == CblasNoTrans) ? 'T' : 'N';
        dgemv_(&t, &n64, &m64, &alpha, A, &lda64, X, &incx64, &beta, Y, &incy64);
    } else {
        t = trans_to_char(transA);
        dgemv_(&t, &m64, &n64, &alpha, A, &lda64, X, &incx64, &beta, Y, &incy64);
    }
}

void cblas_sgemv(CBLAS_ORDER order, CBLAS_TRANSPOSE transA,
                 int M, int N, float alpha, const float* A, int lda,
                 const float* X, int incX, float beta, float* Y, int incY) {
    char t;
    blasint m64 = M, n64 = N, lda64 = lda, incx64 = incX, incy64 = incY;
    if (order == CblasRowMajor) {
        t = (transA == CblasNoTrans) ? 'T' : 'N';
        sgemv_(&t, &n64, &m64, &alpha, A, &lda64, X, &incx64, &beta, Y, &incy64);
    } else {
        t = trans_to_char(transA);
        sgemv_(&t, &m64, &n64, &alpha, A, &lda64, X, &incx64, &beta, Y, &incy64);
    }
}

void cblas_cgemv(CBLAS_ORDER order, CBLAS_TRANSPOSE transA,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* X, int incX, const void* beta, void* Y, int incY) {
    char t;
    blasint m64 = M, n64 = N, lda64 = lda, incx64 = incX, incy64 = incY;
    if (order == CblasRowMajor) {
        t = (transA == CblasNoTrans) ? 'T' : ((transA == CblasTrans) ? 'N' : 'N');
        cgemv_(&t, &n64, &m64, alpha, A, &lda64, X, &incx64, beta, Y, &incy64);
    } else {
        t = trans_to_char(transA);
        cgemv_(&t, &m64, &n64, alpha, A, &lda64, X, &incx64, beta, Y, &incy64);
    }
}

void cblas_zgemv(CBLAS_ORDER order, CBLAS_TRANSPOSE transA,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* X, int incX, const void* beta, void* Y, int incY) {
    char t;
    blasint m64 = M, n64 = N, lda64 = lda, incx64 = incX, incy64 = incY;
    if (order == CblasRowMajor) {
        t = (transA == CblasNoTrans) ? 'T' : ((transA == CblasTrans) ? 'N' : 'N');
        zgemv_(&t, &n64, &m64, alpha, A, &lda64, X, &incx64, beta, Y, &incy64);
    } else {
        t = trans_to_char(transA);
        zgemv_(&t, &m64, &n64, alpha, A, &lda64, X, &incx64, beta, Y, &incy64);
    }
}

/* ============================================================
 * CBLAS Level 1: AXPY (Vector Addition)
 * Not accelerated by NVBLAS, forwarded to CPU BLAS
 * ============================================================ */

void cblas_daxpy(int N, double alpha, const double* X, int incX, double* Y, int incY) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    daxpy_(&n64, &alpha, X, &incx64, Y, &incy64);
}

void cblas_saxpy(int N, float alpha, const float* X, int incX, float* Y, int incY) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    saxpy_(&n64, &alpha, X, &incx64, Y, &incy64);
}

void cblas_caxpy(int N, const void* alpha, const void* X, int incX, void* Y, int incY) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    caxpy_(&n64, alpha, X, &incx64, Y, &incy64);
}

void cblas_zaxpy(int N, const void* alpha, const void* X, int incX, void* Y, int incY) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    zaxpy_(&n64, alpha, X, &incx64, Y, &incy64);
}

/* ============================================================
 * CBLAS Level 1: DOT (Vector Dot Product)
 * Not accelerated by NVBLAS, forwarded to CPU BLAS
 * ============================================================ */

double cblas_ddot(int N, const double* X, int incX, const double* Y, int incY) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    return ddot_(&n64, X, &incx64, Y, &incy64);
}

float cblas_sdot(int N, const float* X, int incX, const float* Y, int incY) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    return sdot_(&n64, X, &incx64, Y, &incy64);
}

void cblas_cdotc_sub(int N, const void* X, int incX, const void* Y, int incY, void* dotc) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    cdotc_(dotc, &n64, X, &incx64, Y, &incy64);
}

void cblas_cdotu_sub(int N, const void* X, int incX, const void* Y, int incY, void* dotu) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    cdotu_(dotu, &n64, X, &incx64, Y, &incy64);
}

void cblas_zdotc_sub(int N, const void* X, int incX, const void* Y, int incY, void* dotc) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    zdotc_(dotc, &n64, X, &incx64, Y, &incy64);
}

void cblas_zdotu_sub(int N, const void* X, int incX, const void* Y, int incY, void* dotu) {
    blasint n64 = N, incx64 = incX, incy64 = incY;
    zdotu_(dotu, &n64, X, &incx64, Y, &incy64);
}
