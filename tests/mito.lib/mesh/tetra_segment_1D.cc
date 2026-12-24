// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/mesh.h>


// cartesian coordinates in 1D
using coordinates_t = mito::geometry::cartesian<1>::coordinates_t;


TEST(Tetra, Segment)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // an empty mesh of simplicial topology in 1D
    auto mesh = mito::mesh::mesh<mito::geometry::segment_t<1>>();

    // build nodes
    auto node_0 = mito::geometry::node(coord_map, { 0.0 });
    auto node_1 = mito::geometry::node(coord_map, { 1.0 });

    // insert cells in the mesh
    mesh.insert({ node_0, node_1 });

    EXPECT_EQ(mesh.nCells(), 1);

    auto tetra_mesh = mito::mesh::tetra(mesh, coord_map, 3);

    EXPECT_EQ(tetra_mesh.nCells(), 8);
}
