// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/mesh.h>


// cartesian coordinates in 3D
using coordinates_t = mito::geometry::cartesian<3>::coordinates_t;


TEST(Tetra, Tetrahedron)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // an empty mesh of tetrahedra
    auto mesh = mito::mesh::mesh<mito::geometry::tetrahedron_t<3>>();

    // build nodes of a tetrahedron
    auto node_1 = mito::geometry::node(coord_map, { 0.0, 0.0, 0.0 });
    auto node_2 = mito::geometry::node(coord_map, { 1.0, 0.0, 0.0 });
    auto node_3 = mito::geometry::node(coord_map, { 0.0, 1.0, 0.0 });
    auto node_4 = mito::geometry::node(coord_map, { 0.0, 0.0, 1.0 });

    // insert tetrahedron in mesh tetrahedron with a positive volume
    mesh.insert({ node_1, node_2, node_3, node_4 });

    // do tetra mesh refinement
    const auto subdivisions = 2;
    auto tetra_mesh = mito::mesh::tetra(mesh, coord_map, subdivisions);
    // assert that the refined mesh has 8 times more elements than the original one
    EXPECT_EQ(tetra_mesh.nCells(), std::pow(8, subdivisions) * mesh.nCells());
}
