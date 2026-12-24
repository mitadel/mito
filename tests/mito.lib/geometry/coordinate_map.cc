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


TEST(CoordinateMap, Cartesian)
{
    // an empty cloud of points in 2D
    auto & point_cloud = mito::geometry::point_cloud<2>();

    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // create two points and insert them in the coordinate map
    auto point0 = point_cloud.point();
    auto point1 = point_cloud.point();
    coord_map.insert(point0, { 0.0, 1.0 });
    coord_map.insert(point1, { 1.0, 0.0 });

    EXPECT_EQ(coordinate_system_t::coordinates({ 0.0, 1.0 }), coord_map.coordinates(point0));
    EXPECT_EQ(coordinate_system_t::coordinates({ 1.0, 0.0 }), coord_map.coordinates(point1));
}


TEST(CoordinateMap, NodePoint)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // create a node and record the coordinates of its point in the coordinate map
    auto node = mito::geometry::node<2>();
    coord_map.insert(node->point(), { 2.0, 3.0 });

    // the coordinate map reports those coordinates for the node's point
    EXPECT_EQ(coordinate_system_t::coordinates({ 2.0, 3.0 }), coord_map.coordinates(node->point()));
}


// end of file
