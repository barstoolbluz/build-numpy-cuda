/*
 * CBLAS to Fortran BLAS Wrapper for NVBLAS Interception
 *
 * This library exports CBLAS symbols (cblas_dgemm, etc.) but calls
 * external Fortran BLAS symbols (dgemm_, etc.). When NVBLAS is loaded
 * via LD_PRELOAD, it intercepts the Fortran BLAS calls for Level-3 operations.
 *
 * Non-Level-3 operations fall through to OpenBLAS (specified in nvblas.conf).
 */

#include <stddef.h>

/* CBLAS enums */
typedef enum { CblasRowMajor = 101, CblasColMajor = 102 } CBLAS_ORDER;
typedef enum { CblasNoTrans = 111, CblasTrans = 112, CblasConjTrans = 113 } CBLAS_TRANSPOSE;
typedef enum { CblasUpper = 121, CblasLower = 122 } CBLAS_UPLO;
typedef enum { CblasNonUnit = 131, CblasUnit = 132 } CBLAS_DIAG;
typedef enum { CblasLeft = 141, CblasRight = 142 } CBLAS_SIDE;

/* Complex types */
typedef struct { float real; float imag; } complex_float;
typedef struct { double real; double imag; } complex_double;

/* External Fortran BLAS declarations (called via dynamic lookup) */
extern void dgemm_(const char*, const char*, const int*, const int*, const int*,
                   const double*, const double*, const int*, const double*, const int*,
                   const double*, double*, const int*);
extern void sgemm_(const char*, const char*, const int*, const int*, const int*,
                   const float*, const float*, const int*, const float*, const int*,
                   const float*, float*, const int*);
extern void cgemm_(const char*, const char*, const int*, const int*, const int*,
                   const complex_float*, const complex_float*, const int*,
                   const complex_float*, const int*,
                   const complex_float*, complex_float*, const int*);
extern void zgemm_(const char*, const char*, const int*, const int*, const int*,
                   const complex_double*, const complex_double*, const int*,
                   const complex_double*, const int*,
                   const complex_double*, complex_double*, const int*);

extern void dsyrk_(const char*, const char*, const int*, const int*,
                   const double*, const double*, const int*,
                   const double*, double*, const int*);
extern void ssyrk_(const char*, const char*, const int*, const int*,
                   const float*, const float*, const int*,
                   const float*, float*, const int*);
extern void csyrk_(const char*, const char*, const int*, const int*,
                   const complex_float*, const complex_float*, const int*,
                   const complex_float*, complex_float*, const int*);
extern void zsyrk_(const char*, const char*, const int*, const int*,
                   const complex_double*, const complex_double*, const int*,
                   const complex_double*, complex_double*, const int*);

extern void dtrsm_(const char*, const char*, const char*, const char*,
                   const int*, const int*, const double*, const double*, const int*,
                   double*, const int*);
extern void strsm_(const char*, const char*, const char*, const char*,
                   const int*, const int*, const float*, const float*, const int*,
                   float*, const int*);
extern void ctrsm_(const char*, const char*, const char*, const char*,
                   const int*, const int*, const complex_float*, const complex_float*, const int*,
                   complex_float*, const int*);
extern void ztrsm_(const char*, const char*, const char*, const char*,
                   const int*, const int*, const complex_double*, const complex_double*, const int*,
                   complex_double*, const int*);

extern void dsymm_(const char*, const char*, const int*, const int*,
                   const double*, const double*, const int*, const double*, const int*,
                   const double*, double*, const int*);
extern void ssymm_(const char*, const char*, const int*, const int*,
                   const float*, const float*, const int*, const float*, const int*,
                   const float*, float*, const int*);
extern void csymm_(const char*, const char*, const int*, const int*,
                   const complex_float*, const complex_float*, const int*,
                   const complex_float*, const int*,
                   const complex_float*, complex_float*, const int*);
extern void zsymm_(const char*, const char*, const int*, const int*,
                   const complex_double*, const complex_double*, const int*,
                   const complex_double*, const int*,
                   const complex_double*, complex_double*, const int*);

extern void chemm_(const char*, const char*, const int*, const int*,
                   const complex_float*, const complex_float*, const int*,
                   const complex_float*, const int*,
                   const complex_float*, complex_float*, const int*);
extern void zhemm_(const char*, const char*, const int*, const int*,
                   const complex_double*, const complex_double*, const int*,
                   const complex_double*, const int*,
                   const complex_double*, complex_double*, const int*);

extern void cherk_(const char*, const char*, const int*, const int*,
                   const float*, const complex_float*, const int*,
                   const float*, complex_float*, const int*);
extern void zherk_(const char*, const char*, const int*, const int*,
                   const double*, const complex_double*, const int*,
                   const double*, complex_double*, const int*);

extern void dtrmm_(const char*, const char*, const char*, const char*,
                   const int*, const int*, const double*, const double*, const int*,
                   double*, const int*);
extern void strmm_(const char*, const char*, const char*, const char*,
                   const int*, const int*, const float*, const float*, const int*,
                   float*, const int*);
extern void ctrmm_(const char*, const char*, const char*, const char*,
                   const int*, const int*, const complex_float*, const complex_float*, const int*,
                   complex_float*, const int*);
extern void ztrmm_(const char*, const char*, const char*, const char*,
                   const int*, const int*, const complex_double*, const complex_double*, const int*,
                   complex_double*, const int*);

/* Level 2 and Level 1 BLAS (not accelerated by NVBLAS, forwarded to CPU BLAS) */
extern void dgemv_(const char*, const int*, const int*, const double*, const double*, const int*,
                   const double*, const int*, const double*, double*, const int*);
extern void sgemv_(const char*, const int*, const int*, const float*, const float*, const int*,
                   const float*, const int*, const float*, float*, const int*);
extern void cgemv_(const char*, const int*, const int*, const complex_float*, const complex_float*, const int*,
                   const complex_float*, const int*, const complex_float*, complex_float*, const int*);
extern void zgemv_(const char*, const int*, const int*, const complex_double*, const complex_double*, const int*,
                   const complex_double*, const int*, const complex_double*, complex_double*, const int*);

extern void daxpy_(const int*, const double*, const double*, const int*, double*, const int*);
extern void saxpy_(const int*, const float*, const float*, const int*, float*, const int*);
extern void caxpy_(const int*, const complex_float*, const complex_float*, const int*, complex_float*, const int*);
extern void zaxpy_(const int*, const complex_double*, const complex_double*, const int*, complex_double*, const int*);

extern double ddot_(const int*, const double*, const int*, const double*, const int*);
extern float sdot_(const int*, const float*, const int*, const float*, const int*);
extern void cdotc_(complex_float*, const int*, const complex_float*, const int*, const complex_float*, const int*);
extern void cdotu_(complex_float*, const int*, const complex_float*, const int*, const complex_float*, const int*);
extern void zdotc_(complex_double*, const int*, const complex_double*, const int*, const complex_double*, const int*);
extern void zdotu_(complex_double*, const int*, const complex_double*, const int*, const complex_double*, const int*);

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
    if (order == CblasRowMajor) {
        /* Row-major: swap A and B, swap transA and transB */
        ta = trans_to_char(transB);
        tb = trans_to_char(transA);
        dgemm_(&ta, &tb, &N, &M, &K, &alpha, B, &ldb, A, &lda, &beta, C, &ldc);
    } else {
        ta = trans_to_char(transA);
        tb = trans_to_char(transB);
        dgemm_(&ta, &tb, &M, &N, &K, &alpha, A, &lda, B, &ldb, &beta, C, &ldc);
    }
}

void cblas_sgemm(CBLAS_ORDER order, CBLAS_TRANSPOSE transA, CBLAS_TRANSPOSE transB,
                 int M, int N, int K,
                 float alpha, const float* A, int lda,
                 const float* B, int ldb,
                 float beta, float* C, int ldc) {
    char ta, tb;
    if (order == CblasRowMajor) {
        ta = trans_to_char(transB);
        tb = trans_to_char(transA);
        sgemm_(&ta, &tb, &N, &M, &K, &alpha, B, &ldb, A, &lda, &beta, C, &ldc);
    } else {
        ta = trans_to_char(transA);
        tb = trans_to_char(transB);
        sgemm_(&ta, &tb, &M, &N, &K, &alpha, A, &lda, B, &ldb, &beta, C, &ldc);
    }
}

void cblas_cgemm(CBLAS_ORDER order, CBLAS_TRANSPOSE transA, CBLAS_TRANSPOSE transB,
                 int M, int N, int K,
                 const void* alpha, const void* A, int lda,
                 const void* B, int ldb,
                 const void* beta, void* C, int ldc) {
    char ta, tb;
    if (order == CblasRowMajor) {
        ta = trans_to_char(transB);
        tb = trans_to_char(transA);
        cgemm_(&ta, &tb, &N, &M, &K, alpha, B, &ldb, A, &lda, beta, C, &ldc);
    } else {
        ta = trans_to_char(transA);
        tb = trans_to_char(transB);
        cgemm_(&ta, &tb, &M, &N, &K, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    }
}

void cblas_zgemm(CBLAS_ORDER order, CBLAS_TRANSPOSE transA, CBLAS_TRANSPOSE transB,
                 int M, int N, int K,
                 const void* alpha, const void* A, int lda,
                 const void* B, int ldb,
                 const void* beta, void* C, int ldc) {
    char ta, tb;
    if (order == CblasRowMajor) {
        ta = trans_to_char(transB);
        tb = trans_to_char(transA);
        zgemm_(&ta, &tb, &N, &M, &K, alpha, B, &ldb, A, &lda, beta, C, &ldc);
    } else {
        ta = trans_to_char(transA);
        tb = trans_to_char(transB);
        zgemm_(&ta, &tb, &M, &N, &K, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    }
}

/* ============================================================
 * CBLAS Level 3: SYRK (Symmetric Rank-K Update)
 * ============================================================ */

void cblas_dsyrk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, double alpha, const double* A, int lda,
                 double beta, double* C, int ldc) {
    char u, t;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'T' : 'N';
        dsyrk_(&u, &t, &N, &K, &alpha, A, &lda, &beta, C, &ldc);
    } else {
        u = uplo_to_char(uplo);
        t = trans_to_char(trans);
        dsyrk_(&u, &t, &N, &K, &alpha, A, &lda, &beta, C, &ldc);
    }
}

void cblas_ssyrk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, float alpha, const float* A, int lda,
                 float beta, float* C, int ldc) {
    char u, t;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'T' : 'N';
        ssyrk_(&u, &t, &N, &K, &alpha, A, &lda, &beta, C, &ldc);
    } else {
        u = uplo_to_char(uplo);
        t = trans_to_char(trans);
        ssyrk_(&u, &t, &N, &K, &alpha, A, &lda, &beta, C, &ldc);
    }
}

void cblas_csyrk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, const void* alpha, const void* A, int lda,
                 const void* beta, void* C, int ldc) {
    char u, t;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'T' : 'N';
        csyrk_(&u, &t, &N, &K, alpha, A, &lda, beta, C, &ldc);
    } else {
        u = uplo_to_char(uplo);
        t = trans_to_char(trans);
        csyrk_(&u, &t, &N, &K, alpha, A, &lda, beta, C, &ldc);
    }
}

void cblas_zsyrk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, const void* alpha, const void* A, int lda,
                 const void* beta, void* C, int ldc) {
    char u, t;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'T' : 'N';
        zsyrk_(&u, &t, &N, &K, alpha, A, &lda, beta, C, &ldc);
    } else {
        u = uplo_to_char(uplo);
        t = trans_to_char(trans);
        zsyrk_(&u, &t, &N, &K, alpha, A, &lda, beta, C, &ldc);
    }
}

/* ============================================================
 * CBLAS Level 3: HERK (Hermitian Rank-K Update)
 * ============================================================ */

void cblas_cherk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, float alpha, const void* A, int lda,
                 float beta, void* C, int ldc) {
    char u, t;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'C' : 'N';
        cherk_(&u, &t, &N, &K, &alpha, A, &lda, &beta, C, &ldc);
    } else {
        u = uplo_to_char(uplo);
        t = (trans == CblasConjTrans) ? 'C' : 'N';
        cherk_(&u, &t, &N, &K, &alpha, A, &lda, &beta, C, &ldc);
    }
}

void cblas_zherk(CBLAS_ORDER order, CBLAS_UPLO uplo, CBLAS_TRANSPOSE trans,
                 int N, int K, double alpha, const void* A, int lda,
                 double beta, void* C, int ldc) {
    char u, t;
    if (order == CblasRowMajor) {
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = (trans == CblasNoTrans) ? 'C' : 'N';
        zherk_(&u, &t, &N, &K, &alpha, A, &lda, &beta, C, &ldc);
    } else {
        u = uplo_to_char(uplo);
        t = (trans == CblasConjTrans) ? 'C' : 'N';
        zherk_(&u, &t, &N, &K, &alpha, A, &lda, &beta, C, &ldc);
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
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        dtrsm_(&s, &u, &t, &d, &N, &M, &alpha, A, &lda, B, &ldb);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        dtrsm_(&s, &u, &t, &d, &M, &N, &alpha, A, &lda, B, &ldb);
    }
}

void cblas_strsm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, float alpha, const float* A, int lda,
                 float* B, int ldb) {
    char s, u, t, d;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        strsm_(&s, &u, &t, &d, &N, &M, &alpha, A, &lda, B, &ldb);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        strsm_(&s, &u, &t, &d, &M, &N, &alpha, A, &lda, B, &ldb);
    }
}

void cblas_ctrsm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, const void* alpha, const void* A, int lda,
                 void* B, int ldb) {
    char s, u, t, d;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ctrsm_(&s, &u, &t, &d, &N, &M, alpha, A, &lda, B, &ldb);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ctrsm_(&s, &u, &t, &d, &M, &N, alpha, A, &lda, B, &ldb);
    }
}

void cblas_ztrsm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, const void* alpha, const void* A, int lda,
                 void* B, int ldb) {
    char s, u, t, d;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ztrsm_(&s, &u, &t, &d, &N, &M, alpha, A, &lda, B, &ldb);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ztrsm_(&s, &u, &t, &d, &M, &N, alpha, A, &lda, B, &ldb);
    }
}

/* ============================================================
 * CBLAS Level 3: SYMM (Symmetric Matrix Multiply)
 * ============================================================ */

void cblas_dsymm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, double alpha, const double* A, int lda,
                 const double* B, int ldb, double beta, double* C, int ldc) {
    char s, u;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        dsymm_(&s, &u, &N, &M, &alpha, A, &lda, B, &ldb, &beta, C, &ldc);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        dsymm_(&s, &u, &M, &N, &alpha, A, &lda, B, &ldb, &beta, C, &ldc);
    }
}

void cblas_ssymm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, float alpha, const float* A, int lda,
                 const float* B, int ldb, float beta, float* C, int ldc) {
    char s, u;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        ssymm_(&s, &u, &N, &M, &alpha, A, &lda, B, &ldb, &beta, C, &ldc);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        ssymm_(&s, &u, &M, &N, &alpha, A, &lda, B, &ldb, &beta, C, &ldc);
    }
}

void cblas_csymm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* B, int ldb, const void* beta, void* C, int ldc) {
    char s, u;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        csymm_(&s, &u, &N, &M, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        csymm_(&s, &u, &M, &N, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    }
}

void cblas_zsymm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* B, int ldb, const void* beta, void* C, int ldc) {
    char s, u;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        zsymm_(&s, &u, &N, &M, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        zsymm_(&s, &u, &M, &N, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    }
}

/* ============================================================
 * CBLAS Level 3: HEMM (Hermitian Matrix Multiply)
 * ============================================================ */

void cblas_chemm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* B, int ldb, const void* beta, void* C, int ldc) {
    char s, u;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        chemm_(&s, &u, &N, &M, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        chemm_(&s, &u, &M, &N, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    }
}

void cblas_zhemm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* B, int ldb, const void* beta, void* C, int ldc) {
    char s, u;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        zhemm_(&s, &u, &N, &M, alpha, A, &lda, B, &ldb, beta, C, &ldc);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        zhemm_(&s, &u, &M, &N, alpha, A, &lda, B, &ldb, beta, C, &ldc);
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
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        dtrmm_(&s, &u, &t, &d, &N, &M, &alpha, A, &lda, B, &ldb);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        dtrmm_(&s, &u, &t, &d, &M, &N, &alpha, A, &lda, B, &ldb);
    }
}

void cblas_strmm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, float alpha, const float* A, int lda,
                 float* B, int ldb) {
    char s, u, t, d;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        strmm_(&s, &u, &t, &d, &N, &M, &alpha, A, &lda, B, &ldb);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        strmm_(&s, &u, &t, &d, &M, &N, &alpha, A, &lda, B, &ldb);
    }
}

void cblas_ctrmm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, const void* alpha, const void* A, int lda,
                 void* B, int ldb) {
    char s, u, t, d;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ctrmm_(&s, &u, &t, &d, &N, &M, alpha, A, &lda, B, &ldb);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ctrmm_(&s, &u, &t, &d, &M, &N, alpha, A, &lda, B, &ldb);
    }
}

void cblas_ztrmm(CBLAS_ORDER order, CBLAS_SIDE side, CBLAS_UPLO uplo,
                 CBLAS_TRANSPOSE transA, CBLAS_DIAG diag,
                 int M, int N, const void* alpha, const void* A, int lda,
                 void* B, int ldb) {
    char s, u, t, d;
    if (order == CblasRowMajor) {
        s = (side == CblasLeft) ? 'R' : 'L';
        u = (uplo == CblasUpper) ? 'L' : 'U';
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ztrmm_(&s, &u, &t, &d, &N, &M, alpha, A, &lda, B, &ldb);
    } else {
        s = side_to_char(side);
        u = uplo_to_char(uplo);
        t = trans_to_char(transA);
        d = diag_to_char(diag);
        ztrmm_(&s, &u, &t, &d, &M, &N, alpha, A, &lda, B, &ldb);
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
    if (order == CblasRowMajor) {
        t = (transA == CblasNoTrans) ? 'T' : 'N';
        dgemv_(&t, &N, &M, &alpha, A, &lda, X, &incX, &beta, Y, &incY);
    } else {
        t = trans_to_char(transA);
        dgemv_(&t, &M, &N, &alpha, A, &lda, X, &incX, &beta, Y, &incY);
    }
}

void cblas_sgemv(CBLAS_ORDER order, CBLAS_TRANSPOSE transA,
                 int M, int N, float alpha, const float* A, int lda,
                 const float* X, int incX, float beta, float* Y, int incY) {
    char t;
    if (order == CblasRowMajor) {
        t = (transA == CblasNoTrans) ? 'T' : 'N';
        sgemv_(&t, &N, &M, &alpha, A, &lda, X, &incX, &beta, Y, &incY);
    } else {
        t = trans_to_char(transA);
        sgemv_(&t, &M, &N, &alpha, A, &lda, X, &incX, &beta, Y, &incY);
    }
}

void cblas_cgemv(CBLAS_ORDER order, CBLAS_TRANSPOSE transA,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* X, int incX, const void* beta, void* Y, int incY) {
    char t;
    if (order == CblasRowMajor) {
        t = (transA == CblasNoTrans) ? 'T' : ((transA == CblasTrans) ? 'N' : 'N');
        cgemv_(&t, &N, &M, alpha, A, &lda, X, &incX, beta, Y, &incY);
    } else {
        t = trans_to_char(transA);
        cgemv_(&t, &M, &N, alpha, A, &lda, X, &incX, beta, Y, &incY);
    }
}

void cblas_zgemv(CBLAS_ORDER order, CBLAS_TRANSPOSE transA,
                 int M, int N, const void* alpha, const void* A, int lda,
                 const void* X, int incX, const void* beta, void* Y, int incY) {
    char t;
    if (order == CblasRowMajor) {
        t = (transA == CblasNoTrans) ? 'T' : ((transA == CblasTrans) ? 'N' : 'N');
        zgemv_(&t, &N, &M, alpha, A, &lda, X, &incX, beta, Y, &incY);
    } else {
        t = trans_to_char(transA);
        zgemv_(&t, &M, &N, alpha, A, &lda, X, &incX, beta, Y, &incY);
    }
}

/* ============================================================
 * CBLAS Level 1: AXPY (Vector Addition)
 * Not accelerated by NVBLAS, forwarded to CPU BLAS
 * ============================================================ */

void cblas_daxpy(int N, double alpha, const double* X, int incX, double* Y, int incY) {
    daxpy_(&N, &alpha, X, &incX, Y, &incY);
}

void cblas_saxpy(int N, float alpha, const float* X, int incX, float* Y, int incY) {
    saxpy_(&N, &alpha, X, &incX, Y, &incY);
}

void cblas_caxpy(int N, const void* alpha, const void* X, int incX, void* Y, int incY) {
    caxpy_(&N, alpha, X, &incX, Y, &incY);
}

void cblas_zaxpy(int N, const void* alpha, const void* X, int incX, void* Y, int incY) {
    zaxpy_(&N, alpha, X, &incX, Y, &incY);
}

/* ============================================================
 * CBLAS Level 1: DOT (Vector Dot Product)
 * Not accelerated by NVBLAS, forwarded to CPU BLAS
 * ============================================================ */

double cblas_ddot(int N, const double* X, int incX, const double* Y, int incY) {
    return ddot_(&N, X, &incX, Y, &incY);
}

float cblas_sdot(int N, const float* X, int incX, const float* Y, int incY) {
    return sdot_(&N, X, &incX, Y, &incY);
}

void cblas_cdotc_sub(int N, const void* X, int incX, const void* Y, int incY, void* dotc) {
    cdotc_(dotc, &N, X, &incX, Y, &incY);
}

void cblas_cdotu_sub(int N, const void* X, int incX, const void* Y, int incY, void* dotu) {
    cdotu_(dotu, &N, X, &incX, Y, &incY);
}

void cblas_zdotc_sub(int N, const void* X, int incX, const void* Y, int incY, void* dotc) {
    zdotc_(dotc, &N, X, &incX, Y, &incY);
}

void cblas_zdotu_sub(int N, const void* X, int incX, const void* Y, int incY, void* dotu) {
    zdotu_(dotu, &N, X, &incX, Y, &incY);
}
