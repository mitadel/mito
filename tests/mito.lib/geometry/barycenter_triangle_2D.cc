// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/geometry.h>


// cartesian coordinate system in 2D
using coordinate_system_t = mito::geometry::cartesian<2>;
// the type of coordinates
using coordinates_t = coordinate_system_t::coordinates_t;


TEST(Barycenter, Triangle2D)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // build three nodes
    auto node_0 = mito::geometry::node(coord_map, { 0.0, 0.0 });
    auto node_1 = mito::geometry::node(coord_map, { 1.0, 0.0 });
    auto node_2 = mito::geometry::node(coord_map, { 0.5, 0.5 });

    // build a triangle embedded in 2D
    auto triangle = mito::geometry::triangle(node_0, node_1, node_2);

    // compute the barycenter position
    auto barycenter = mito::geometry::barycenter(triangle, coord_map);

    // check that the barycenter position is correct
    EXPECT_TRUE(barycenter == coordinate_system_t::coordinates({ 0.5, 1.0 / 6.0 }));

    // all done
    return;
}


// end of file
