cmake_minimum_required(VERSION 3.18)
project(particleTransport LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CheckLanguage)
check_language(CUDA)

set(SRC_FILES
  src/main.cpp
  src/io/vtk_writer.cpp
)

if(CMAKE_CUDA_COMPILER)
  enable_language(CUDA)
  message(STATUS "CUDA found.  Will build using GPU-acceleration.")
  add_compile_definitions(USE_CUDA)

  set(CMAKE_CUDA_ARCHITECTURES 75) # for 2070s 

  list(APPEND SRC_FILES
    src/cuda/simulation.cu
    src/cuda/transport_kernels.cu
  )
else()
  message(STATUS "CUDA not found.  Will build using CPU-only fallback.")

  list(APPEND SRC_FILES
    src/cpu/simulation.cpp
  )
endif()

add_executable(particleTransport ${SRC_FILES})

find_package(OpenMP)
if(OpenMP_CXX_FOUND)
  target_link_libraries(particletransport PUBLIC OpenMP::OpenMP_CXX)
endif()
