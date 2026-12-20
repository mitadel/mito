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


TEST(CoordinateSystem, Cartesian)
{
    // an empty cloud of points in 2D
    auto & point_cloud = mito::geometry::point_cloud<2>();

    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    // create and place two points
    auto point0 = point_cloud.point();
    auto point1 = point_cloud.point();
    coord_system.place(point0, { 0.0, 1.0 });
    coord_system.place(point1, { 1.0, 0.0 });

    EXPECT_EQ(coordinate_system_t::coordinates({ 0.0, 1.0 }), coord_system.coordinates(point0));
    EXPECT_EQ(coordinate_system_t::coordinates({ 1.0, 0.0 }), coord_system.coordinates(point1));
}


// end of file
