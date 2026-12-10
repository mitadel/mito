// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// mito support
#include <iostream>
#include <mito.h>
// Hermith shape functions
#include "../../lib/mito/fem/elements/euler_bernouli_beam/public.h"


// cartesian coordinates in 3D
using coordinates_t = mito::geometry::cartesian<3>::coordinates_t;
// the metric space type
using metric_space_t = mito::geometry::euclidean_metric_space<coordinates_t>;

// simplicial cells in 2D
using cell_t = mito::geometry::segment_t<3>;
// third degree finite elements shape function
constexpr int degree = 3;
// assemble the finite element type
using finite_element_t = mito::fem::finite_element_family<cell_t, degree>;

// linear system of equations with petsc backend
using linear_system_t = mito::linalg::petsc::linear_system_t;
// petsc krylov solver
using matrix_solver_t = mito::linalg::petsc::ksp_t;

// the x scalar field in 3D
constexpr auto x = mito::geometry::cartesian<3>::x;
// the y scalar field in 3D
constexpr auto y = mito::geometry::cartesian<3>::y;
// the z scalar field in 3D
constexpr auto z = mito::geometry::cartesian<3>::z;


// MiTo's existing linear shape-function class
using shape_t = mito::fem::ShapeSegmentHermite;

// Type of reference coordinates
using coord_t = shape_t::reference_element_type::parametric_coordinates_type;

// Create the shape-function object
constexpr auto element = shape_t{};

// Define coordinates xi = 0 and xi = 1
constexpr auto p0 = coord_t{ 0.0 };
constexpr auto p1 = coord_t{ 1.0 };


constexpr auto e0 = mito::tensor::e_0<1>;

int

main()
{
    // create petsc environment
    auto environment = mito::linalg::petsc::environment();


    // make a channel
    journal::info_t channel("apps.template");

    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    std::ifstream fileStream("segment.summit");
    auto mesh = mito::io::summit::reader<mito::geometry::segment_t<3>>(fileStream, coord_system);


    // normal fields
    constexpr auto v_2 = mito::tensor::e_1<3>;
    constexpr auto v_3 = mito::tensor::e_2<3>;
    constexpr auto normal_field_1 = mito::functions::constant<coordinates_t>(v_2);
    constexpr auto normal_field_2 = mito::functions::constant<coordinates_t>(v_3);

    // create a submanifold on {mesh} with the appropriate normal fields
    auto manifold =
        mito::manifolds::submanifold(mesh, coord_system, normal_field_1, normal_field_2);


    // get the boundary mesh
    auto boundary_mesh = mito::mesh::boundary(mesh);

    // the zero field
    auto zero = mito::functions::zero<coordinates_t>;

    // zero node
    decltype(boundary_mesh) fixed_boundary{};
    for (const auto & node : boundary_mesh) {
        if (coord_system.coordinates(node->point()) == coord_system.origin()) {
            fixed_boundary.insert(node);
        }
    }

    // set homogeneous  boundary condition
    auto constraints = mito::constraints::dirichlet_bc(fixed_boundary, zero);

    // the function space (linear elements on the manifold)
    auto function_space = mito::fem::function_space<finite_element_t>(manifold, constraints);


    // EI declaration with value 1
    auto EI_value = 1.0;
    // EI tensor
    auto EI = EI_value * mito::functions::identity<coordinates_t, 3>();

    // Stiffness matrix LHS
    auto K = mito::fem::blocks::stiffness<finite_element_t, 2>(EI);


    // Total length
    double L = 0.0;

    for (const auto & N : function_space.elements()) {
        L += N.length();
    }


    // Point Force and Moment declaration
    auto P = 100.0;
    auto M = 1000.0;

    // distributed load
    auto q = mito::functions::constant<coordinates_t>(100.0);
    // distributed moment
    auto mom = 100.0 * mito::functions::sin(std::numbers::pi * x);


    // Force function
    auto f = mito::functions::function([P, L, mom](const coordinates_t & x) {
        if (x[0] == 0.0) {
            return -mom(x);
        } else if (x[0] == L) {
            return P + mom(x);
        } else {
            return 0.0;
        }
    });


    // Moment function
    auto m = mito::functions::function([M, L](const coordinates_t & x) {
        if (x[0] == L) {
            return M;
        } else {
            return 0.0;
        }
    });


    //  Nodal force vector in FEM RHS
    auto F_nodal = mito::fem::blocks::nodal_load<finite_element_t>(f, m);

    // distrbuted force and moment
    auto dist = q - mito::functions::derivative<0>(mom);
    // Distributed force vector in FEM RHS
    auto F_distributed = mito::fem::blocks::source<finite_element_t, 2>(dist);

    // Total Force in FEM RHS
    auto F = F_nodal + F_distributed;

    // create the weak form and populate it with the blocks
    auto weakform = mito::fem::weakform(K, F);

    // the discrete system
    auto discrete_system =
        mito::fem::discrete_system<linear_system_t>("mysystem", function_space, weakform);

    // instantiate a linear solver for the discrete system
    auto solver = mito::solvers::linear_solver<matrix_solver_t>(discrete_system);

    // set options for the backend {petsc} matrix solver
    solver.set_options("-ksp_type preonly -pc_type cholesky");

    // solve the system
    solver.solve();

    solver.print();

    // get the solution field
    const auto & solution = discrete_system.solution();

    for (const auto & N : solution.nodal_values()) {
        std::cout << N.second << std::endl;
    }

    // report
    channel << "the mito application template" << journal::endl;


    // all done
    return 0;
}

// cd /workspaces/mito
// cmake --build build-beam
// cd /workspaces/mito/apps/beam
// ../../build-beam/main
