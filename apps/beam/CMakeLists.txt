# cmake setup
cmake_minimum_required(VERSION 3.25)

# the template app project
project(template)

# find {mito}
find_package(mito)

# schedule main file for compilation
add_executable(euler_bernouli_beam "Euler_Bernouli_beam.cc")

# schedule main file for compilation
add_executable(timoshenko_beam "Timoshenko_beam.cc")

# additional compilation flags
set(CMAKE_CXX_FLAGS "-fdiagnostics-color=always -Wall -Wextra -pedantic -Werror -Wno-psabi")

# link against {mito}
target_link_libraries(euler_bernouli_beam mito::mito)
target_link_libraries(timoshenko_beam mito::mito)