// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/geometry.h>


TEST(CoordinateSystem, Concept)
{
    // cartesian, polar and spherical are coordinate systems
    static_assert(mito::geometry::coordinate_system_c<mito::geometry::cartesian<1>>);
    static_assert(mito::geometry::coordinate_system_c<mito::geometry::cartesian<2>>);
    static_assert(mito::geometry::coordinate_system_c<mito::geometry::cartesian<3>>);
    static_assert(mito::geometry::coordinate_system_c<mito::geometry::polar>);
    static_assert(mito::geometry::coordinate_system_c<mito::geometry::spherical>);

    // a set of coordinates is not a coordinate system
    static_assert(
        !mito::geometry::coordinate_system_c<mito::geometry::cartesian_coordinates_t<2>>);

    // a coordinate map is not a coordinate system
    static_assert(!mito::geometry::coordinate_system_c<
                  mito::geometry::coordinate_map_t<mito::geometry::cartesian_coordinates_t<2>>>);

    // neither is an arbitrary type
    static_assert(!mito::geometry::coordinate_system_c<int>);
}


TEST(CoordinateSystem, Dimension)
{
    // the dimension of a coordinate system is that of its coordinates
    static_assert(mito::geometry::cartesian<1>::dim == 1);
    static_assert(mito::geometry::cartesian<2>::dim == 2);
    static_assert(mito::geometry::cartesian<3>::dim == 3);
    static_assert(mito::geometry::polar::dim == 2);
    static_assert(mito::geometry::spherical::dim == 3);
}


// end of file
