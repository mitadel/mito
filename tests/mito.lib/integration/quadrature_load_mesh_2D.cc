// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito.h>


// cartesian coordinate system in 2D
using coordinate_system_t = mito::geometry::cartesian<2>;
// the type of coordinates
using coordinates_t = coordinate_system_t::coordinates_t;
// the euclidean metric space type
using metric_space_t = mito::geometry::euclidean_metric_space<coordinates_t>;

// the {x} function in 2D
constexpr auto x_0 = coordinate_system_t::x;
// the {y} function in 2D
constexpr auto x_1 = coordinate_system_t::y;


TEST(Quadrature, LoadMeshTriangles)
{
    // make a channel
    journal::info_t channel("tests.quadrature");

    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    // load mesh
    std::ifstream fileStream("square.summit");
    auto mesh = mito::io::summit::reader<mito::geometry::triangle_t<2>>(fileStream, coord_system);
    auto manifold = mito::manifolds::manifold(mesh, coord_system, metric_space_t::w);

    // instantiate a scalar field
    auto f = mito::functions::cos(x_0 * x_1);

    // instantiate a GAUSS integrator with degree of exactness equal to 2
    auto integrator = mito::quadrature::integrator<mito::quadrature::GAUSS, 2>(manifold);

    auto result = integrator.integrate(f);
    auto exact = 0.9460830607878437;
    channel << "Integration of cos(x*y): Result = " << result
            << ", Error = " << std::fabs(result - exact) << journal::endl;
    EXPECT_NEAR(result, exact, 1.e-7);
}

// end of file
