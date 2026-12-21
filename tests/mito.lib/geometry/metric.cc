// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/geometry.h>


TEST(Metric, Cartesian)
{
    // cartesian coordinate system in 2D
    using coordinate_system_t = mito::geometry::cartesian<2>;

    // the type of coordinates
    using coordinates_t = coordinate_system_t::coordinates_t;

    // a point in space
    constexpr auto point = coordinate_system_t::coordinates({ 2.0, 1.0 });

    // the Euclidean metric in cartesian coordinates
    constexpr auto euclidean_metric = mito::geometry::euclidean_metric_space<coordinates_t>::g;

    // check that the metric is compatible with the type of coordinates
    static_assert(
        mito::geometry::compatible_metric_c<decltype(euclidean_metric), coordinates_t>);

    // check that the metric field at a point is the identity
    static_assert(euclidean_metric(point) == mito::tensor::diagonal_matrix_t<2>({ 1.0, 1.0 }));
}

TEST(Metric, Polar)
{
    // polar coordinate system
    using coordinate_system_t = mito::geometry::polar;

    // the type of coordinates
    using coordinates_t = coordinate_system_t::coordinates_t;

    // pick a radius
    constexpr auto r = mito::tensor::scalar_t{ 2.0 };

    // a point in space
    constexpr auto point = coordinate_system_t::coordinates({ r, 3.0 });

    // the Euclidean metric in polar coordinates
    constexpr auto polar_metric = mito::geometry::euclidean_metric_space<coordinates_t>::g;

    // check that the metric is compatible with the type of coordinates
    static_assert(mito::geometry::compatible_metric_c<decltype(polar_metric), coordinates_t>);

    // check that the metric field at a point is e_rr + r^2 e_tt
    static_assert(polar_metric(point) == mito::tensor::diagonal_matrix_t<2>({ 1.0, r * r }));
}

TEST(Metric, Spherical)
{
    // spherical coordinate system
    using coordinate_system_t = mito::geometry::spherical;

    // the type of coordinates
    using coordinates_t = coordinate_system_t::coordinates_t;

    // pick a radius
    constexpr auto r = mito::tensor::scalar_t{ 2.0 };
    // and an angle
    constexpr auto theta = mito::tensor::scalar_t{ 1.5 };

    // a point in space
    constexpr auto point = coordinate_system_t::coordinates({ r, theta, 3.0 });

    // the Euclidean metric in spherical coordinates
    constexpr auto spherical_metric = mito::geometry::euclidean_metric_space<coordinates_t>::g;

    // check that the metric is compatible with the type of coordinates
    static_assert(
        mito::geometry::compatible_metric_c<decltype(spherical_metric), coordinates_t>);

    // check that the metric field at a point is e_rr + r^2 e_tt + r^2 * sin^2(t) * e_pp
    static_assert(
        spherical_metric(point)
        == mito::tensor::diagonal_matrix_t<3>(
            { 1.0, r * r, r * r * std::sin(theta) * std::sin(theta) }));
}


// end of file
