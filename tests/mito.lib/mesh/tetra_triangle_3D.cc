// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/mesh.h>


// cartesian coordinates in 3D
using coordinates_t = mito::geometry::cartesian<3>::coordinates_t;


TEST(Tetra, Triangle3D)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // an empty mesh of triangles in 3D
    auto mesh = mito::mesh::mesh<mito::geometry::triangle_t<3>>();

    // build nodes of a triangle (counterclockwise order)
    auto node_1 = mito::geometry::node(coord_map, { 0.0, 0.0, 1.0 });
    auto node_2 = mito::geometry::node(coord_map, { 1.0, 0.0, 0.0 });
    auto node_3 = mito::geometry::node(coord_map, { 0.0, 1.0, 0.0 });

    // insert triangle in mesh
    mesh.insert({ node_1, node_2, node_3 });

    // do tetra mesh refinements
    auto tetra_mesh = mito::mesh::tetra(mesh, coord_map, 2);
}
