#include "core/particle_soa.h"
#include "cpu/simulation.cpp"
#include "io/vtk_writer.cpp"
#include <cmath>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#ifdef __CUDACC__
// CUDA device code here
__global__ void particlePushKernel(float *x, float *y, float *z, int N) {
  int idx = blockIdx.x * blockDim.x + threadIdx.x;
  if (idx > N) {
    x[idx] += 1.0f;
  }
}
#endif

void launchParticlePush(float *x, float *y, float *z, int N) {
#ifdef __CUDACC__
  // exec path on pc
  int threads = 256;
  int blocks = (N + threads - 1) / threads;
  particlePushKernel<<<blocks, threads>>>(x, y, z, N);
  cudaDeviceSynchronize();
#else
  // exec path on laptop
#pragma omp parallel for
  for (int i = 0; i < N; ++i) {
    x[i] += 1.0f;
  }
#endif
}

int main() {
  const int num_particles = 1000000;
  const int grid_re = 64;
  const float box_size = 50.0f;
  const int total_timesteps = 50;
  const int export_interval = 5;

  std::vector<float> h_pos_x(num_particles);
  std::vector<float> h_pos_y(num_particles);
  std::vector<float> h_pos_z(num_particles);

  std::vector<float> h_vel_x(num_particles);
  std::vector<float> h_vel_y(num_particles);
  std::vector<float> h_vel_z(num_particles);
  std::vector<int> h_active_status(num_particles, 1);

  std::vector<int> h_metadata(1);
  h_metadata[0] = num_particles;

  ParticleSoA particles {
    h_pos_x.data(), h_pos_y.data(), h_pos_z.data(), h_vel_x.data(),
        h_vel_y.data(), h_vel_z.data(), h_active_status.data(),
        reinterpret_cast<int *>(h_metadata[0])
  }
}
