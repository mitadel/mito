// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/geometry.h>


// cartesian coordinates in 2D
using coordinates_t = mito::geometry::cartesian<2>::coordinates_t;

// polar coordinates in 2D
using polar_coordinates_t = mito::geometry::polar::coordinates_t;


TEST(Point, TestPoint)
{
    // point cloud
    auto & cloud = mito::geometry::point_cloud<2>();

    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // create a point and insert it in the coordinate map
    auto point_0 = cloud.point();
    coord_map.insert(point_0, { 1.0, 1.0 });

    // check the distance of a point from itself is zero
    EXPECT_DOUBLE_EQ(mito::geometry::distance(point_0, point_0, coord_map), 0.0);

    // create another point and insert it in the coordinate map
    auto point_1 = cloud.point();
    coord_map.insert(point_1, { 2.0, 2.0 });

    // check that the computed distance of the two points is correct
    EXPECT_DOUBLE_EQ(mito::geometry::distance(point_0, point_1, coord_map), std::sqrt(2.0));

    // convert the coordinate map to polar coordinates
    auto polar_coord_map = mito::geometry::coordinate_map<polar_coordinates_t>(coord_map);

    // check the distances do not change
    EXPECT_DOUBLE_EQ(mito::geometry::distance(point_0, point_0, polar_coord_map), 0.0);
    EXPECT_DOUBLE_EQ(mito::geometry::distance(point_0, point_1, polar_coord_map), std::sqrt(2.0));
}
