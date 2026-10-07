// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito.h>


// the type of coordinates
using coordinates_t = mito::geometry::cartesian<2>::coordinates_t;
// the metric space type
using metric_space_t = mito::geometry::euclidean_metric_space<coordinates_t>;
// the type of discretization node
using discretization_node_t = mito::discrete::discretization_node_t;
// the type of cell
using cell_t = mito::geometry::triangle_t<2>;


TEST(Fem, IsoparametricTriangle)
{
    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system_t<coordinates_t>();

    // an atlas under the coordinate system
    auto atlas = mito::manifolds::atlas<cell_t>(coord_system);

    // build nodes
    auto node_0 = mito::geometry::node(coord_system, { 0.0, 0.0 });
    auto node_1 = mito::geometry::node(coord_system, { 1.0, 0.0 });
    auto node_2 = mito::geometry::node(coord_system, { 0.0, 1.0 });

    // make a geometric simplex
    auto triangle = mito::geometry::triangle(node_0, node_1, node_2);

    // make a manifold element from the segment
    auto element = mito::manifolds::parametrized_element(
        triangle, atlas.parametrization(triangle), metric_space_t::w);

    {
        // build the discretization nodes
        auto discretization_node_0 = discretization_node_t();
        auto discretization_node_1 = discretization_node_t();
        auto discretization_node_2 = discretization_node_t();

        // the degree of the finite element
        constexpr int degree = 1;
        // assemble the finite element type
        using finite_element_t = mito::fem::isoparametric_finite_element_t<cell_t, degree>;

        // a finite element
        auto element_p1 = mito::fem::finite_element<finite_element_t>(
            element, { discretization_node_0, discretization_node_1, discretization_node_2 });

        // the coefficient field
        auto coefficient = mito::functions::identity<coordinates_t, 2>();

        // a grad grad matrix block
        constexpr int doe_diffusion = 2 * (finite_element_t::degree - 1);
        auto grad_grad_block =
            mito::fem::blocks::grad_grad_block<finite_element_t, doe_diffusion>(coefficient);

        // the analytical elementary stiffness matrix
        auto analytical_block = 1.0 / 2.0 * mito::tensor::matrix_t<3>{ 2.0, -1.0, -1.0, -1.0, 1.0,
                                                                       0.0, -1.0, 0.0,  1.0 };

        // compute the elementary contribution of the block
        auto computed_block = grad_grad_block.compute(element_p1);

        // compute the error
        auto error = mito::tensor::norm(computed_block - analytical_block);

        // check the error is zero to machine precision
        EXPECT_DOUBLE_EQ(0.0, error);
    }

    {
        // build the discretization nodes
        auto discretization_node_0 = discretization_node_t();
        auto discretization_node_1 = discretization_node_t();
        auto discretization_node_2 = discretization_node_t();
        auto discretization_node_3 = discretization_node_t();
        auto discretization_node_4 = discretization_node_t();
        auto discretization_node_5 = discretization_node_t();

        // the degree of the finite element
        constexpr int degree = 2;
        // assemble the finite element type
        using finite_element_t = mito::fem::isoparametric_finite_element_t<cell_t, degree>;

        // a finite element
        auto element_p2 = mito::fem::finite_element<finite_element_t>(
            element, { discretization_node_0, discretization_node_1, discretization_node_2,
                       discretization_node_3, discretization_node_4, discretization_node_5 });

        // the diffusivity field
        auto diffusivity = mito::functions::identity<coordinates_t, 2>();

        // a grad grad matrix block
        constexpr int doe_diffusion = 2 * (finite_element_t::degree - 1);
        auto diffusion_block =
            mito::fem::blocks::grad_grad_block<finite_element_t, doe_diffusion>(diffusivity);

        // the analytical elementary stiffness matrix
        auto analytical_block = mito::tensor::matrix_t<6>{
            1.0,        1.0 / 6.0,  1.0 / 6.0,  -2.0 / 3.0, 0.0,        -2.0 / 3.0,
            1.0 / 6.0,  1.0 / 2.0,  0.0,        -2.0 / 3.0, 0.0,        0.0,
            1.0 / 6.0,  0.0,        1.0 / 2.0,  0.0,        0.0,        -2.0 / 3.0,
            -2.0 / 3.0, -2.0 / 3.0, 0.0,        8.0 / 3.0,  -4.0 / 3.0, 0.0,
            0.0,        0.0,        0.0,        -4.0 / 3.0, 8.0 / 3.0,  -4.0 / 3.0,
            -2.0 / 3.0, 0.0,        -2.0 / 3.0, 0.0,        -4.0 / 3.0, 8.0 / 3.0
        };

        // compute the elementary contribution of the block
        auto computed_block = diffusion_block.compute(element_p2);

        // compute the error
        auto error = mito::tensor::norm(computed_block - analytical_block);

        // check the error is reasonable
        EXPECT_NEAR(0.0, error, 1.e-14);
    }

    // all done
    return;
}