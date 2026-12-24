// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/geometry.h>


// cartesian coordinate system in 3D
using coordinate_system_t = mito::geometry::cartesian<3>;
// the type of coordinates
using coordinates_t = coordinate_system_t::coordinates_t;


TEST(Barycenter, Tetrahedron3D)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // build four nodes
    auto node_0 = mito::geometry::node(coord_map, { 0.0, 0.0, 0.0 });
    auto node_1 = mito::geometry::node(coord_map, { 1.0, 0.0, 0.0 });
    auto node_2 = mito::geometry::node(coord_map, { 0.0, 1.0, 0.0 });
    auto node_3 = mito::geometry::node(coord_map, { 0.0, 0.0, 1.0 });

    // build a tetrahedron embedded in 3D
    auto tetrahedron = mito::geometry::tetrahedron(node_0, node_1, node_2, node_3);

    // compute the barycenter position
    auto barycenter = mito::geometry::barycenter(tetrahedron, coord_map);

    // check that the barycenter position is correct
    EXPECT_TRUE(barycenter == coordinate_system_t::coordinates({ 0.25, 0.25, 0.25 }));

    // all done
    return;
}


// end of file
