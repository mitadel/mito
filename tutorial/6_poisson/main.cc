// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// mito support
#include <mito.h>

// strip namespace
using namespace mito;
using namespace mito::operators;
using std::numbers::pi;


// GEOMETRIC SETTING

// cartesian coordinate system in 2D
using coordinate_system_t = geometry::cartesian<2>;

// the {x} and {y} functions in 2D cartesian coordinates
constexpr auto x = coordinate_system_t::x;
constexpr auto y = coordinate_system_t::y;

// the {e_x} and {e_y} basis vectors in 2D
constexpr auto e_x = coordinate_system_t::e_x;
constexpr auto e_y = coordinate_system_t::e_y;

// the {e_xx} and {e_yy} basis tensors in 2D
constexpr auto e_xx = coordinate_system_t::e_xx;
constexpr auto e_yy = coordinate_system_t::e_yy;

// the type of coordinates
using coordinates_t = coordinate_system_t::coordinates_t;

// the metric space type
using metric_space_t = geometry::euclidean_metric_space<coordinates_t>;


// FINITE ELEMENT DISCRETIZATION PARAMETERS

// simplicial cells in 2D
using cell_t = geometry::triangle_t<2>;
// second degree finite elements
constexpr int degree = 2;
// assemble the finite element type
using finite_element_t = fem::finite_element_family<cell_t, degree>;


// LINEAR SOLVER PARAMETERS

// linear system of equations with petsc backend
using linear_system_t = linalg::petsc::linear_system_t;
// petsc krylov solver
using matrix_solver_t = linalg::petsc::ksp_t;


int
main()
{
    // INITIALIZATION OF SIMULATION ENVIRONMENT

    // create petsc environment
    auto environment = linalg::petsc::environment();

    // make a channel
    journal::info_t channel("tutorial.poisson");

    // report
    channel << "a mito tutorial on poisson's pde" << journal::endl;


    // READ THE MESH AND ENDOW IT WITH A GEOMETRIC STRUCTURE

    // the coordinate system
    auto coord_system = geometry::coordinate_system<coordinates_t>();

    // read the mesh of a square in 2D
    std::ifstream fileStream("square.summit");
    auto mesh = io::summit::reader<cell_t>(fileStream, coord_system);

    // create the body manifold
    auto manifold = manifolds::manifold(mesh, coord_system, metric_space_t::w);


    // MANUFACTURE THE RIGHT HAND SIDE BASED ON A CHOSEN EXACT SOLUTION

    // the exact solution field
    auto u_ex = functions::sin(pi * x) * functions::sin(pi * y);

    // the diffusivity field
    constexpr auto diffusivity = 1.0 * (e_xx + e_yy);

    // run the solution through the pde to get the right hand side
    auto f = -divergence(diffusivity * gradient(u_ex));


    // WRITE THE DATA TO VTK FILES FOR VISUALIZATION

#ifdef WITH_VTK
    // the forcing term mesh field on the mesh (for visualization)
    auto forcing = discrete::mesh_field(mesh, coord_system, f, "forcing term");

    // the exact solution mesh field on the mesh (for visualization)
    auto exact_solution = discrete::mesh_field(mesh, coord_system, u_ex, "exact solution");

    // write mesh to vtk file
    auto writer = io::vtk::field_writer("poisson_square_data", mesh, coord_system);

    // sign {forcing} up with the writer
    writer.record(forcing);

    // sign {exact_solution} up with the writer
    writer.record(exact_solution);

    // write output file
    writer.write();
#endif


    // FINITE ELEMENT FUNCTION SPACE

    // get the boundary mesh
    auto boundary_mesh = mesh::boundary(mesh);

    // the zero field
    auto zero = functions::zero<coordinates_t>;

    // set homogeneous Dirichlet boundary condition
    auto constraints = constraints::dirichlet_bc(boundary_mesh, zero);

    // the function space (linear elements on the manifold)
    auto function_space = fem::function_space<finite_element_t>(manifold, constraints);


    // FINITE ELEMENT WEAK FORMULATION

    // a grad grad matrix block
    auto fem_lhs_block = fem::blocks::diffusion<finite_element_t>(diffusivity);

    // a source term block
    auto fem_rhs_block = fem::blocks::source<finite_element_t, 2>(f);

    // create the weak form and populate it with the blocks
    auto weakform = fem::weakform(fem_lhs_block, fem_rhs_block);


    // CREATE A DISCRETE LINEAR SYSTEM AND SOLVE IT

    // the discrete system
    auto discrete_system =
        fem::discrete_system<linear_system_t>("mysystem", function_space, weakform);

    // instantiate a linear solver for the discrete system
    auto solver = solvers::linear_solver<matrix_solver_t>(discrete_system);

    // set options for the backend {petsc} matrix solver
    solver.set_options("-ksp_type preonly -pc_type cholesky");

    // solve the system
    solver.solve();


    // ERROR ANALYSIS

    // get the solution field
    const auto & solution = discrete_system.solution();

    // compute the L2 error
    auto error_L2 = fem::compute_l2_norm<2>(function_space, solution, u_ex);
    // report
    channel << "L2 error: " << error_L2 << journal::endl;

    // compute the H1 error
    auto error_H1 = fem::compute_h1_norm<2, 2>(function_space, solution, u_ex);
    // report
    channel << "H1 error: " << error_H1 << journal::endl;


    // WRITE THE SOLUTION TO A VTK FILE FOR VISUALIZATION

#ifdef WITH_VTK
    // write mesh to vtk file
    auto writer_solution =
        io::vtk::field_writer("poisson_square_solution", function_space, coord_system);

    // sign {solution} up with the writer
    writer_solution.record(solution.nodal_values(), "numerical solution");

    // write output file
    writer_solution.write();
#endif

    // all done
    return 0;
}

// end of file
