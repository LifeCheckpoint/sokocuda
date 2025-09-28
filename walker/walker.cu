#include "walker.h"
#include "mapfile.h"

#include <cuda_runtime.h>
#include <curand.h>
#include <curand_kernel.h>
#include <stdio.h>

// 2D 地图查找
__device__ __forceinline__ bit1 get_map(cudaTextureObject_t tex_map, bit8 x_coords, bit8 y_coords) {
    return tex2D<bit1>(tex_map, x_coords, y_coords);
}

// 玩家进行一轮位移的模拟
__device__ void random_walk_iter(
    curandState_t *state, // 随机数状态
    const int step, // 每轮步数
    cudaTextureObject_t tex_map, // 地图纹理对象
    bit8* player_pos, // 玩家位置
    bit8* boxes_pos // 箱子位置
) {
    for (int s = 0; s < step; s++) {
        bit8 dir = curand(state) % 4;
        bit8 dx = D_X_MAP[dir];
        bit8 dy = D_Y_MAP[dir];
        bit8 place_1st = get_map(tex_map, player_pos[0] + dx, player_pos[1] + dy);
        bit8 place_2nd = get_map(tex_map, player_pos[0] + 2 * dx, player_pos[1] + 2 * dy);

        bool box_movable = (place_1st == B_BOX & place_2nd == B_AIR);
        bool player_movable = box_movable | (place_1st == B_AIR);

        // 玩家坐标移动尝试
        player_pos[0] += dx * player_movable;
        player_pos[1] += dy * player_movable;

        // 箱子坐标移动尝试
        #pragma unroll
        for (int i = 0; i < BOX_NUM; i++) {
            // 计算是否是目标箱子的掩码
            bit8 is_target_box = (boxes_pos[i * 2 + 0] == player_pos[0] + dx) & (boxes_pos[i * 2 + 1] == player_pos[1] + dy);
            boxes_pos[i * 2 + 0] += dx * (is_target_box & box_movable);
            boxes_pos[i * 2 + 1] += dy * (is_target_box & box_movable);
        }
    }
}

/*
    随机游走内核函数
    每个线程从一个初始状态开始，进行多步随机游走，并记录结果
*/
__global__ void random_walk(
    cudaTextureObject_t tex_map, // 地图纹理对象
    const int epoch, // 随机游走轮数
    const int step_per_epoch, // 每轮游走步数
    curandState_t *states, // 随机数状态

    const bit8 *start_player_x_g, // 玩家起始位置 X
    const bit8 *start_player_y_g, // 玩家起始位置 Y
    const bit8 *start_boxes_x_g, // 箱子起始位置 X
    const bit8 *start_boxes_y_g, // 箱子起始位置 Y

    bit8 *res_player_x_g, // 玩家结果位置 X
    bit8 *res_player_y_g, // 玩家结果位置 Y
    bit8 *res_boxes_x_g, // 箱子结果位置 X
    bit8 *res_boxes_y_g  // 箱子结果位置 Y
) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    
    // 每个线程使用不同的随机数状态
    curandState_t local_state = states[idx];

    // 读取每个线程对应的玩家起始位置和箱子起始位置
    // 理论上这些变量应该会被放入寄存器，需要检查
    bit8 player_pos[2] = {start_player_x_g[idx], start_player_y_g[idx]};
    bit8 boxes_pos[BOX_NUM * 2];
    for (int i = 0; i < BOX_NUM; ++i) {
        boxes_pos[i * 2 + 0] = start_boxes_x_g[idx * BOX_NUM + i];
        boxes_pos[i * 2 + 1] = start_boxes_y_g[idx * BOX_NUM + i];
    }

    // 进行随机游走
    for (int e = 0; e < epoch; e++) {
        random_walk_iter(&local_state, step_per_epoch, tex_map, player_pos, boxes_pos);

        // 向全局内存对应位置写入游走结果
        res_player_x_g[idx * epoch + e] = player_pos[0];
        res_player_y_g[idx * epoch + e] = player_pos[1];
        for (int i = 0; i < BOX_NUM; ++i) {
            res_boxes_x_g[(idx * epoch + e) * BOX_NUM + i] = boxes_pos[i * 2 + 0];
            res_boxes_y_g[(idx * epoch + e) * BOX_NUM + i] = boxes_pos[i * 2 + 1];
        }
    }
}

// 初始化随机数状态的核函数
__global__ void init_curand_states(curandState_t *states, unsigned long long seed, int n) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < n) {
        curand_init(seed, idx, 0, &states[idx]);
    }
}

__host__ int main() {
    // 创建 MAP
    cudaArray* cuArray_map;
    cudaChannelFormatDesc channelDesc_map = cudaCreateChannelDesc<bit1>();
    cudaMallocArray(&cuArray_map, &channelDesc_map, MAP_WIDTH, MAP_HEIGHT);

    // 纹理描述符
    cudaTextureDesc texDesc_2d = {};
    texDesc_2d.addressMode[0] = cudaAddressModeClamp;
    texDesc_2d.addressMode[1] = cudaAddressModeClamp;
    texDesc_2d.filterMode = cudaFilterModePoint;
    texDesc_2d.readMode = cudaReadModeElementType;
    texDesc_2d.normalizedCoords = 0;
    
    // MAP 数据拷贝
    bit1 map_2d[MAP_HEIGHT][MAP_WIDTH];
    for (int i = 0; i < MAP_HEIGHT * MAP_WIDTH; ++i) {
        int row = i / MAP_WIDTH;
        int col = i % MAP_WIDTH;
        map_2d[row][col] = MAP[i];
    }
    cudaMemcpy2DToArray(cuArray_map, 0, 0, map_2d, MAP_WIDTH * sizeof(bit1), MAP_WIDTH * sizeof(bit1), MAP_HEIGHT, cudaMemcpyHostToDevice);
    
    // 创建资源描述符
    cudaResourceDesc resDesc_map = {};
    resDesc_map.resType = cudaResourceTypeArray;
    resDesc_map.res.array.array = cuArray_map;
    
    // 创建纹理对象
    cudaTextureObject_t tex_map = 0;
    cudaCreateTextureObject(&tex_map, &resDesc_map, &texDesc_2d, NULL);

    // 设置参数
    const int num_threads = 1024;
    const int epoch = 100;
    const int step_per_epoch = 10;
    
    // 分配随机数状态内存
    curandState_t *d_states;
    cudaMalloc(&d_states, num_threads * sizeof(curandState_t));
    
    // 初始化随机数状态
    dim3 block(256);
    dim3 grid((num_threads + block.x - 1) / block.x);
    
    init_curand_states<<<grid, block>>>(d_states, RND_SEED, num_threads);
    cudaDeviceSynchronize();
    
    // 分配起始位置内存
    bit8 *d_start_player_x, *d_start_player_y;
    bit8 *d_start_boxes_x, *d_start_boxes_y;
    cudaMalloc(&d_start_player_x, num_threads * sizeof(bit8));
    cudaMalloc(&d_start_player_y, num_threads * sizeof(bit8));
    cudaMalloc(&d_start_boxes_x, num_threads * BOX_NUM * sizeof(bit8));
    cudaMalloc(&d_start_boxes_y, num_threads * BOX_NUM * sizeof(bit8));
    
    // 分配结果内存
    bit8 *d_res_player_x, *d_res_player_y;
    bit8 *d_res_boxes_x, *d_res_boxes_y;
    cudaMalloc(&d_res_player_x, num_threads * epoch * sizeof(bit8));
    cudaMalloc(&d_res_player_y, num_threads * epoch * sizeof(bit8));
    cudaMalloc(&d_res_boxes_x, num_threads * epoch * BOX_NUM * sizeof(bit8));
    cudaMalloc(&d_res_boxes_y, num_threads * epoch * BOX_NUM * sizeof(bit8));
    
    // 初始化起始位置数据
    bit8 *h_start_player_x = new bit8[num_threads];
    bit8 *h_start_player_y = new bit8[num_threads];
    bit8 *h_start_boxes_x = new bit8[num_threads * BOX_NUM];
    bit8 *h_start_boxes_y = new bit8[num_threads * BOX_NUM];
    
    for (int i = 0; i < num_threads; i++) {
        h_start_player_x[i] = PLAYER_START_X;
        h_start_player_y[i] = PLAYER_START_Y;
        for (int j = 0; j < BOX_NUM; j++) {
            h_start_boxes_x[i * BOX_NUM + j] = BOX_START_X[j];
            h_start_boxes_y[i * BOX_NUM + j] = BOX_START_Y[j];
        }
    }
    
    // 拷贝起始数据到GPU
    cudaMemcpy(d_start_player_x, h_start_player_x, num_threads * sizeof(bit8), cudaMemcpyHostToDevice);
    cudaMemcpy(d_start_player_y, h_start_player_y, num_threads * sizeof(bit8), cudaMemcpyHostToDevice);
    cudaMemcpy(d_start_boxes_x, h_start_boxes_x, num_threads * BOX_NUM * sizeof(bit8), cudaMemcpyHostToDevice);
    cudaMemcpy(d_start_boxes_y, h_start_boxes_y, num_threads * BOX_NUM * sizeof(bit8), cudaMemcpyHostToDevice);
    
    // 调用随机游走核函数
    random_walk<<<grid, block>>>(
        tex_map, epoch, step_per_epoch, d_states,
        d_start_player_x, d_start_player_y, d_start_boxes_x, d_start_boxes_y,
        d_res_player_x, d_res_player_y, d_res_boxes_x, d_res_boxes_y
    );
    cudaDeviceSynchronize();
    
    // 检查CUDA错误
    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess) {
        printf("CUDA kernel error: %s\n", cudaGetErrorString(err));
    }
    
    printf("随机游走完成，处理了 %d 个线程，每个线程 %d 轮，每轮 %d 步\n",
           num_threads, epoch, step_per_epoch);
    
    // 清理资源
    delete[] h_start_player_x;
    delete[] h_start_player_y;
    delete[] h_start_boxes_x;
    delete[] h_start_boxes_y;
    
    cudaFree(d_states);
    cudaFree(d_start_player_x);
    cudaFree(d_start_player_y);
    cudaFree(d_start_boxes_x);
    cudaFree(d_start_boxes_y);
    cudaFree(d_res_player_x);
    cudaFree(d_res_player_y);
    cudaFree(d_res_boxes_x);
    cudaFree(d_res_boxes_y);
    
    cudaDestroyTextureObject(tex_map);
    cudaFreeArray(cuArray_map);

    return 0;
}