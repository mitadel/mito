// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// mito support
#include <mito.h>


// strip namespace
using namespace mito;
using namespace mito::fields;
using namespace mito::operators;
using namespace mito::tensor;


// cartesian coordinate system in 2D
using coordinate_system_t = mito::geometry::cartesian<2>;

// the {x} and {y} functions in 2D cartesian coordinates
constexpr auto x = coordinate_system_t::x;
constexpr auto y = coordinate_system_t::y;

// the {e_x} and {e_y} basis vectors in 2D
constexpr auto e_x = coordinate_system_t::e_x;
constexpr auto e_y = coordinate_system_t::e_y;


int
main()
{
    // make a channel
    journal::info_t channel("tutorial.fields");

    // report
    channel << "a mito tutorial on fields" << journal::endl;

    // a vector field
    auto f = functions::sin(x * y) * e_x + functions::cos(x * y) * e_y;

    // a point in space
    auto x = coordinate_system_t::coordinates({ 1.0, -0.5 });

    // the divergence of the gradient transposed of {f}
    auto div_grad_T = divergence(transpose(gradient(f)));

    // the gradient of the divergence of {f}
    auto grad_div = gradient(divergence(f));

    // report result
    channel << "div(grad^T(f)) = " << div_grad_T(x) << journal::endl;
    channel << "grad(div(f)) = " << grad_div(x) << journal::endl;

    // all done
    return 0;
}