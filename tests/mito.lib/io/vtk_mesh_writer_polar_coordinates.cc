// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/io.h>
#include <mito/mesh.h>


// polar coordinates in 2D
using coordinates_t = mito::geometry::polar::coordinates_t;


TEST(VtkWriter, MeshPolarCoordinates)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // read summit mesh
    std::ifstream fileStream("disk_polar.summit");
    auto mesh = mito::io::summit::reader<mito::geometry::triangle_t<2>>(fileStream, coord_map);

    // write mesh to vtk file
    mito::io::vtk::grid_writer("disk_polar", mesh, coord_map).write();
}