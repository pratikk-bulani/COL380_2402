#include <bits/stdc++.h>
#include <cuda_runtime.h>

__global__ void shiftRight(float *A) {
    int idx = threadIdx.x;
    float temp = A[idx];
    __syncthreads();
    A[(idx+1) % blockDim.x] = temp;
}

void callGPUcode(float *h_A, int buffer_size) {
    /*
        Students have to fill the shiftRight output back to h_A pointer
    */

    // Device pointer
    float *d_A;

    // Allocate CUDA buffer of size = buffer_size for the buffer pointer
    cudaMalloc((void**)&d_A, buffer_size);

    // Copy data from host to device
    cudaMemcpy(d_A, h_A, buffer_size, cudaMemcpyHostToDevice);

    // Start the clock
    std::chrono::_V2::system_clock::time_point start_clock = std::chrono::high_resolution_clock::now();
    std::chrono::_V2::system_clock::time_point stop_clock;

    // Launch the kernel to perform element-wise square
    shiftRight<<<1, buffer_size>>>(d_A);

    // Wait for the kernel to complete
    cudaDeviceSynchronize();

    // Stop clock
    stop_clock = std::chrono::high_resolution_clock::now();

    // Copy the result from device to host
    cudaMemcpy(h_A, d_A, buffer_size, cudaMemcpyDeviceToHost);

    // Free device memory
    cudaFree(d_A);

    // Fetch the execution time
    std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(stop_clock - start_clock).count() << std::endl;
}

int main() {
    int buffer_size = 1024;

    float *h_A = (float*)malloc(buffer_size * sizeof(float));
    // Students should assume that buffer A is filled randomly. Students don't have to modify the data of h_A buffer.

    callGPUcode(h_A, buffer_size);

    free(h_A);

    return 0;
}