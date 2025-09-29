#ifndef XORSHIFT64_H
#define XORSHIFT64_H

#include <cuda_runtime.h>

using uint64 = unsigned long long;

// xorshift64状态结构
struct xorshift64_state {
    uint64 x;
};

// xorshift64算法核心函数
__device__ __forceinline__ uint64 xorshift64(uint64 x) {
    x ^= x << 5;
    x ^= x >> 11;
    x ^= x << 54;
    return x;
}

// 生成随机数并更新状态
__device__ __forceinline__ unsigned int xorshift64_rand(xorshift64_state* state) {
    state->x = xorshift64(state->x);
    return (unsigned int)(state->x & 0xFFFFFFFF);
}

// 初始化xorshift64状态
__device__ __forceinline__ void xorshift64_init(xorshift64_state* state, uint64 seed, int sequence) {
    // 使用种子和序列号生成初始状态，确保不同线程有不同的初始值
    state->x = seed + sequence;
    // 如果初始值为0，设置为一个非零值（xorshift不能从0开始）
    if (state->x == 0) {
        state->x = 1;
    }
    // 运行几次算法让状态充分混合
    for (int i = 0; i < 16; i++) {
        state->x = xorshift64(state->x);
    }
}

// 全局初始化核函数
__global__ void init_xorshift64_states(xorshift64_state* states, uint64 seed, int n) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < n) {
        xorshift64_init(&states[idx], seed, idx);
    }
}

#endif // XORSHIFT64_H