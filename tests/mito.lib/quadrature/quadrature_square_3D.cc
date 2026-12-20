// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/quadrature.h>


// strip the namespace
using mito::tensor::vector_t;
using mito::real;
using mito::quadrature::GAUSS;

// cartesian coordinate system in 3D
using coordinate_system_t = mito::geometry::cartesian<3>;
// the type of coordinates
using coordinates_t = coordinate_system_t::coordinates_t;


TEST(Quadrature, Square)
{
    // make a channel
    journal::info_t channel("tests.quadrature");

    /**
     * Mesh with four cells:
        (0,1)           (1,1)
          4               2
          +---------------+
          | .           . |
          |   .       .   |
          |     .   .     |
          |       . 3     |
          |     .   .     |
          |   .       .   |
          | .           . |
          +---------------+
          0               1
        (0,0)           (1,0)
    */

    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    // an empty mesh of simplicial topology in 3D
    auto mesh = mito::mesh::mesh<mito::geometry::triangle_t<3>>();

    // build coordinates
    constexpr auto x_0 = coordinate_system_t::coordinates({ 0.0, 0.0, 0.0 });
    constexpr auto x_1 = coordinate_system_t::coordinates({ 1.0, 0.0, 1.0 });
    constexpr auto x_2 = coordinate_system_t::coordinates({ 1.0, 1.0, 1.0 });
    constexpr auto x_3 = coordinate_system_t::coordinates({ 0.5, 0.5, 0.5 });
    constexpr auto x_4 = coordinate_system_t::coordinates({ 0.0, 1.0, 0.0 });

    // create nodes
    auto node_0 = mito::geometry::node(coord_system, x_0);
    auto node_1 = mito::geometry::node(coord_system, x_1);
    auto node_2 = mito::geometry::node(coord_system, x_2);
    auto node_3 = mito::geometry::node(coord_system, x_3);
    auto node_4 = mito::geometry::node(coord_system, x_4);

    // insert triangles in mesh
    mesh.insert({ node_0, node_1, node_3 });
    mesh.insert({ node_1, node_2, node_3 });
    mesh.insert({ node_2, node_4, node_3 });
    mesh.insert({ node_4, node_0, node_3 });

    // the normal vector to the square
    constexpr auto cross = mito::tensor::cross(x_1 - x_0, x_2 - x_0);
    constexpr auto normal_vector = cross / mito::tensor::norm(cross);
    constexpr auto normal_field = mito::functions::constant<coordinates_t>(normal_vector);

    // create a submanifold on {mesh} with the appropriate normal fields
    auto manifold = mito::manifolds::submanifold(mesh, coord_system, normal_field);

    // This instantiates a quad rule on the cells (pairing cell type and degree of exactness)
    auto integrator = mito::quadrature::integrator<GAUSS, 2 /* degree of exactness */>(manifold);

    // a scalar field
    auto f_xy =
        mito::functions::function([](const coordinates_t & x) -> real { return x[0] * x[1]; });

    // integrate the field
    real result = integrator.integrate(f_xy);
    // the exact solution
    constexpr auto exact = real{ 0.35355339059327384 };

    // report
    channel << "Integration of x*y in 3D: Result = " << result
            << ", Error = " << std::fabs(result - exact) << journal::endl;

    // check the result
    EXPECT_DOUBLE_EQ(result, exact);
}

// end of file
