// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/operators.h>


// cartesian coordinate system in 2D
using coordinate_system_t = mito::geometry::cartesian<2>;
// the type of coordinates
using coordinates_t = coordinate_system_t::coordinates_t;

// the {x} function in 2D
constexpr auto x0 = coordinate_system_t::x;
// the {y} function in 2D
constexpr auto x1 = coordinate_system_t::y;

// the basis for vectors in 2D
static constexpr auto e_0 = mito::tensor::e_0<2>;
static constexpr auto e_1 = mito::tensor::e_1<2>;

// pi sixth
constexpr auto pi_sixth = std::numbers::pi / 6.0;
// pi fourth
constexpr auto pi_fourth = std::numbers::pi / 4.0;


TEST(Identities, DivGrad)
{
    // the sine function
    constexpr auto sin = mito::functions::sin;

    // the cosine function
    constexpr auto cos = mito::functions::cos;

    // a vector field
    constexpr auto f = sin(x0 * x1) * e_0 + cos(x0 * x1) * e_1;

    // a point in space
    constexpr auto x = mito::geometry::coordinates<coordinates_t>({ pi_sixth, pi_fourth });

    // the divergence of the gradient transposed of {f}
    constexpr auto div_grad_T =
        mito::operators::divergence(mito::functions::transpose(mito::operators::gradient(f)));

    // the gradient of the divergence of {f}
    constexpr auto grad_div = mito::operators::gradient(mito::operators::divergence(f));

    // check result
    static_assert(div_grad_T(x) == grad_div(x));
}
