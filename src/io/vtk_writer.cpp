#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

class VTKWriter {
  /** Exports Radiation flux onto a mapped structured mesh.
   * @param filenmae    Target output file path.
   * @param nx, ny, nz  Grid resolution.
   * @param spacing     Distance scaling between grid cells.
   * @param flux        Flattened array with flux values.
   */
public:
  static void write_grid_data(const std::string &filename, int nx, int ny,
                              int nz, float spacing,
                              const std::vector<float> &flux) {
    std::ofstream vtk_file(filename);
    if (!vtk_file.is_open()) {
      std::cerr << "Error: Could not open file for VTK export: " << filename
                << std::endl;
      return;
    }

    int total_points = nx * ny * nz;

    float dx = spacing / static_cast<float>(nx);
    float dy = spacing / static_cast<float>(ny);
    float dz = spacing / static_cast<float>(nz);

    vtk_file << "# vtk DataFile Version 3.0\n";
    vtk_file << "3D Particle Transport Flux Grid Simulation Frame";
    vtk_file << "ASCII\n";
    vtk_file << "DATASET STRUCTURED_POINTS\n";
    vtk_file << "DIMENSIONS: " << nx << ", " << ny << ", " << nz << "\n";
    vtk_file << "ORIGIN: 0.0, 0.0, 0.0\n";
    vtk_file << "SPACING: " << spacing << ", " << spacing << ", " << spacing
             << "\n";
    vtk_file << "POINT_DATA: " << total_points << "\n";
    vtk_file << "SCALARS radiationFlux float 1\n";
    vtk_file << "LOOKUP_TABLE default\n";

    for (float flux_val : flux) {
      vtk_file << flux_val << "\n";
    }
    vtk_file.close();
  }
};
