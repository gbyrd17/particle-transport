#include "../core/simulation.h"
#include "../core/particle_soa.h"
#include "../core/soa_inspector.h"
#include "../io/vtk_writer.cpp"
#include <random>
#include <string>
#include <vector>

void ParticleSim::export_visualization_frame(int frame_index,
                                             std::vector<float> &flux_grid) {
  std::string filename =
      "output/radiation_flux_" + std::to_string(frame_index) + ".vtk";

#ifdef USE_CUDA
  cudaMemcpy(host_data.data(), device_data_ptr, sizeof(float) * total_cells,
             cudaMemcpyDeviceToHost);
#endif

  VTKWriter::write_grid_data(filename, res, res, res, 0.5f, flux_grid);
}

class CPUEngine {
private:
  int nx, ny, nz;
  float box_size;
  float dx, dy, dz;

  float sigma_t; // Macroscopic cross section (interaction probability per cm)
  float sigma_s; // Scattering cross section (probability of bounce vs absorb)
public:
  CPUEngine(int res_x, int res_y, int res_z, float size)
      : nx(res_x), ny(res_y), nz(res_z), box_size(size) {
    dx = box_size / nx;
    dy = box_size / ny;
    dz = box_size / nz;
  }

  void transport_particles(ParticleSoA &particles,
                           std::vector<float> &flux_grid) {
    size_t num_particles = SOAInspector::get_length(particles);

#pragma omp parallel {
    std::random_device rd;
    std::mt19937 gen((rd) ^ omp_get_thread_number());
    std::uniform_real_distribution<float> dis(0.00001f, 1.0f);

#pragma omp for
    for (size_t p = 0; p < num_particles; ++p) {
      if (particles.active_status[p] == 1)
        continue;

      float u = dis(gen);
      float distance = -std::log(u) / sigma_t;

      particles.pos_x[p] += distance * particles.vel_x[p];
      particles.pos_y[p] += distance * particles.vel_x[p];
      particles.pos_z[p] += distance * particles.vel_z[p];

      bool isEscaped =
          (particles.pos_x[p] < 0.0f || particles.pos_x[p] >= box_size ||
           particles.pos_y[p] < 0.0f || particles.pos_y[p] >= box_size ||
           particles.pos_z[p] < 0.0f || particles.pos_z[p] >= box_size);
      if (isEscaped) {
        particles.active_status[p] = 0;
        continue;
      }

      int g_x = static_cast<int>(particles.pos_x[p] / dx);
      int g_y = static_cast<int>(particles.pos_y[p] / dy);
      int g_z = static_cast<int>(particles.pos_z[p] / dz);
      int grid_index = (g_z * ny * nx) + (g_y * nx) + g_x;

#pragma omp atomic
      flux_grid[grid_index] += 1.0f;

      if (dis(gen) < (sigma_s / sigma_t)) {
        // sample new random recoil vector
        // TODO: IMPLEMENT ACTUAL SCATTERING ANGLE PROBABILITY
        float phi = 2.0f * M_PI * dis(gen);
        float costheta = 1.0f - 2.0f * dis(gen);
        float sintheta = std::sqrt(1.0f - costheta * costheta);

        particles.vel_x[p] = sintheta * std::cos(phi);
        particles.vel_y[p] = sintheta * std::sin(phi);
        particles.vel_z[p] = costheta;
      } else {
        particles.active_status = 0; // particle was absorbed
      }
    }
  }
};
