/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int s00, s01, s02, s03;
    int s10, s11, s12, s13;
    int s20, s21, s22, s23;
    int a0, a1, a2, v;

    for (int i = 0; i < N; i += 3) {
        for (int j = 0; j < N; j += 4) {
            s00 = s01 = s02 = s03 = 0;
            s10 = s11 = s12 = s13 = 0;
            s20 = s21 = s22 = s23 = 0;
            for (int k = 0; k < M; k++) {
                a0 = A[i][k];
                a1 = i + 1 < N ? A[i + 1][k] : 0;
                a2 = i + 2 < N ? A[i + 2][k] : 0;

                v = B[k][j];
                s00 += a0 * v;
                s10 += a1 * v;
                s20 += a2 * v;
                if (j + 1 < N) {
                    v = B[k][j + 1];
                    s01 += a0 * v;
                    s11 += a1 * v;
                    s21 += a2 * v;
                }
                if (j + 2 < N) {
                    v = B[k][j + 2];
                    s02 += a0 * v;
                    s12 += a1 * v;
                    s22 += a2 * v;
                }
                if (j + 3 < N) {
                    v = B[k][j + 3];
                    s03 += a0 * v;
                    s13 += a1 * v;
                    s23 += a2 * v;
                }
            }

            C[i][j] = s00;
            if (j + 1 < N)
                C[i][j + 1] = s01;
            if (j + 2 < N)
                C[i][j + 2] = s02;
            if (j + 3 < N)
                C[i][j + 3] = s03;
            if (i + 1 < N) {
                C[i + 1][j] = s10;
                if (j + 1 < N)
                    C[i + 1][j + 1] = s11;
                if (j + 2 < N)
                    C[i + 1][j + 2] = s12;
                if (j + 3 < N)
                    C[i + 1][j + 3] = s13;
            }
            if (i + 2 < N) {
                C[i + 2][j] = s20;
                if (j + 1 < N)
                    C[i + 2][j + 1] = s21;
                if (j + 2 < N)
                    C[i + 2][j + 2] = s22;
                if (j + 3 < N)
                    C[i + 2][j + 3] = s23;
            }
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
