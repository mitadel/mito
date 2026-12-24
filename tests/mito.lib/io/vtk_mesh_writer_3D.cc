// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/io.h>
#include <mito/mesh.h>


// cartesian coordinates in 3D
using coordinates_t = mito::geometry::cartesian<3>::coordinates_t;


TEST(VtkWriter, Mesh3D)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // read summit mesh
    std::ifstream fileStream("cube.summit");
    auto mesh = mito::io::summit::reader<mito::geometry::tetrahedron_t<3>>(fileStream, coord_map);

    // write mesh to vtk file
    mito::io::vtk::grid_writer("cube", mesh, coord_map).write();
}