// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/manifolds.h>


// spherical coordinate system
using coordinate_system_t = mito::geometry::spherical;
// spherical coordinates
using coordinates_t = coordinate_system_t::coordinates_t;

// the {r} function in spherical coordinates
constexpr auto r = coordinate_system_t::r;
// the {theta} function in spherical coordinates
constexpr auto theta = coordinate_system_t::theta;
// the {phi} function in spherical coordinates
constexpr auto phi = coordinate_system_t::phi;

// the basis vectors in spherical coordinates
constexpr auto e_r = coordinate_system_t::e_r;
constexpr auto e_t = coordinate_system_t::e_theta;
constexpr auto e_p = coordinate_system_t::e_phi;

// the metric space type
using metric_space_t = mito::geometry::euclidean_metric_space<coordinates_t>;

// pi sixth
constexpr auto pi_sixth = std::numbers::pi / 6.0;
constexpr auto pi_fourth = std::numbers::pi / 4.0;


TEST(Manifolds, SphericalGradient)
{
    // the basis one-forms
    constexpr auto dr = metric_space_t::dx<0>;
    constexpr auto dt = metric_space_t::dx<1>;
    constexpr auto dp = metric_space_t::dx<2>;

    // a scalar field
    constexpr auto f = r * mito::functions::sin(theta) * mito::functions::cos(phi);

    // df/dr = sin(theta) * cos(phi)
    constexpr auto df0 = mito::functions::derivative<0>(f);

    // df/dtheta = r * cos(theta) * cos(phi)
    constexpr auto df1 = mito::functions::derivative<1>(f);

    // df/dphi = - r * cos(theta) * sin(phi)
    constexpr auto df2 = mito::functions::derivative<2>(f);

    // a point in space {r = 2.0, theta = pi / 6.0, phi = pi / 6.0}
    constexpr auto x = mito::geometry::spherical::coordinates({ 2.0, pi_sixth, pi_fourth });

    // the gradient form
    constexpr auto gradient_form = df0 * dr + df1 * dt + df2 * dp;

    // check that the contraction of the gradient form with the basis vectors yields the partial
    // derivatives
    EXPECT_DOUBLE_EQ(df0(x), gradient_form(x)(e_r(x)));
    EXPECT_DOUBLE_EQ(df1(x), gradient_form(x)(e_t(x)));
    EXPECT_DOUBLE_EQ(df2(x), gradient_form(x)(e_p(x)));

    // the gradient vector
    constexpr auto grad_vector = metric_space_t::metric_equivalent(gradient_form);

    //  the well-known formula for the gradient vector in spherical coordinates
    constexpr auto formula =
        df0 * e_r + (1.0 / (r * r)) * df1 * e_t
        + (1.0 / (r * r * mito::functions::sin(theta) * mito::functions::sin(theta))) * df2 * e_p;

    // check that the gradient vector can also be computed with the well-known formula
    EXPECT_TRUE(mito::tensor::norm(grad_vector(x) - formula(x)) < 1.e-15);
}


// end of file
