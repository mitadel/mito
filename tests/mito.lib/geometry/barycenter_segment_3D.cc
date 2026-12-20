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


TEST(Barycenter, Segment3D)
{
    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    // build two nodes
    auto node_0 = mito::geometry::node(coord_system, { 0.0, 0.0, 1.0 });
    auto node_1 = mito::geometry::node(coord_system, { 1.0, 0.0, 0.0 });

    // build a segment embedded in 3D
    auto segment = mito::geometry::segment(node_0, node_1);

    // compute the barycenter position
    auto barycenter = mito::geometry::barycenter(segment, coord_system);

    // check that the barycenter position is correct
    EXPECT_TRUE(barycenter == coordinate_system_t::coordinates({ 0.5, 0.0, 0.5 }));

    // all done
    return;
}


// end of file
