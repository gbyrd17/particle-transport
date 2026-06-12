#pragma once
#include "particle_soa.h"
#include <vector>

class ParticleSim {
public:
  ParticleSim(int num_particles, int grid_res);
  ~ParticleSim();

  void initialize();
  void run_timestep(float dt);
  void export_visualization_frame(int frame_index,
                                  std::vector<float> &flux_grid);

private:
  int N;
  int res;
  ParticleSoA host_data;

#ifdef USE_CUDA
  ParticleSoA device_data;
#endif
};
