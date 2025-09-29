#ifndef WALKER_H
#define WALKER_H

#include <cuda_runtime.h>
#include <stdlib.h>
#include <stdio.h>

// #define DEBUGING

using bit16 = uchar2;
using bit8 = unsigned char;
using bit1 = unsigned char;  // 修改为unsigned char以支持CUDA纹理

__host__ constexpr int _const_power(int base, int exp) {
    int res = 1;
    for (int i = 0; i < exp; ++i) res *= base;
    return res;
}

constexpr bit8 B_AIR = 0;
constexpr bit8 B_WALL = 1;
constexpr bit8 B_BOX = 2;

enum Direction {
	UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3, STAY = 4
};

constexpr unsigned long long RND_SEED = 1145141919810ULL;


// CUDA错误检查宏
#define CUDA_CHECK(call) \
    do { \
        cudaError_t err = call; \
        if (err != cudaSuccess) { \
            fprintf(stderr, "CUDA错误 at %s:%d: %s (%s)\n", \
                    __FILE__, __LINE__, cudaGetErrorString(err), #call); \
            exit(EXIT_FAILURE); \
        } \
    } while(0)

// CUDA核函数错误检查宏
#define CUDA_CHECK_KERNEL() \
    do { \
        cudaError_t err = cudaGetLastError(); \
        if (err != cudaSuccess) { \
            fprintf(stderr, "CUDA核函数启动错误 at %s:%d: %s\n", \
                    __FILE__, __LINE__, cudaGetErrorString(err)); \
            exit(EXIT_FAILURE); \
        } \
        err = cudaDeviceSynchronize(); \
        if (err != cudaSuccess) { \
            fprintf(stderr, "CUDA核函数执行错误 at %s:%d: %s\n", \
                    __FILE__, __LINE__, cudaGetErrorString(err)); \
            exit(EXIT_FAILURE); \
        } \
    } while(0)

// CUDA核函数异步错误检查宏（不等待同步）
#define CUDA_CHECK_KERNEL_ASYNC() \
    do { \
        cudaError_t err = cudaGetLastError(); \
        if (err != cudaSuccess) { \
            fprintf(stderr, "CUDA核函数启动错误 at %s:%d: %s\n", \
                    __FILE__, __LINE__, cudaGetErrorString(err)); \
            exit(EXIT_FAILURE); \
        } \
    } while(0)

#endif