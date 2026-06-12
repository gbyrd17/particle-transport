#pragma once

// structure of arrays for performance
struct ParticleSoA {
  float *pos_x;
  float *pos_y;
  float *pos_z;

  float *vel_x;
  float *vel_y;
  float *vel_z;

  int *active_status; // =0 => absorbed/escaped, =1 => tracking

  int* _alloc_metadata;
};
