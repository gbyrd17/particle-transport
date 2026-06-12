#pragma once
#include "particle_soa.h"
#include <stddef.h>

class SOAInspector{
  public: 
    /**
     * Tool to inspect the particle soa by keeping some metadata
     */
    static inline size_t get_length(const ParticleSoA& soa) {
      if (!soa._alloc_metadata) {return 0;}

      return static_cast<size_t>(soa._alloc_metadata[0]);
    }
};
