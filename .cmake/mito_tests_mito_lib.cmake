#
# Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
#


# functions
mito_test_driver(tests/mito.lib/functions/algebra.cc)
mito_test_driver(tests/mito.lib/functions/function_from_functor.cc)
mito_test_driver(tests/mito.lib/functions/derivative_constants.cc)
mito_test_driver(tests/mito.lib/functions/derivative_chain_rule.cc)
mito_test_driver(tests/mito.lib/functions/derivative_higher_order.cc)
mito_test_driver(tests/mito.lib/functions/derivative_sum.cc)
mito_test_driver(tests/mito.lib/functions/derivative_subscript.cc)
mito_test_driver(tests/mito.lib/functions/derivative_product.cc)
mito_test_driver(tests/mito.lib/functions/derivative_inverse.cc)
mito_test_driver(tests/mito.lib/functions/partial_derivatives.cc)
mito_test_driver(tests/mito.lib/functions/tensor_derivatives.cc)

#  geometry
mito_test_driver(tests/mito.lib/geometry/coordinates.cc)
mito_test_driver(tests/mito.lib/geometry/coordinate_system.cc)
mito_test_driver(tests/mito.lib/geometry/coordinate_transformation.cc)
mito_test_driver(tests/mito.lib/geometry/barycenter_segment_1D.cc)
mito_test_driver(tests/mito.lib/geometry/barycenter_segment_2D.cc)
mito_test_driver(tests/mito.lib/geometry/barycenter_segment_3D.cc)
mito_test_driver(tests/mito.lib/geometry/barycenter_triangle_2D.cc)
mito_test_driver(tests/mito.lib/geometry/barycenter_triangle_3D.cc)
mito_test_driver(tests/mito.lib/geometry/barycenter_tetrahedron_3D.cc)
mito_test_driver(tests/mito.lib/geometry/segment_2D.cc)
mito_test_driver(tests/mito.lib/geometry/triangle_3D.cc)
mito_test_driver(tests/mito.lib/geometry/triangle_2D.cc)
mito_test_driver(tests/mito.lib/geometry/tetrahedron_3D.cc)
mito_test_driver(tests/mito.lib/geometry/cell_directors.cc)
mito_test_driver(tests/mito.lib/geometry/point.cc)
mito_test_driver(tests/mito.lib/geometry/euclidean_metric_1D.cc)
mito_test_driver(tests/mito.lib/geometry/euclidean_metric_2D.cc)
mito_test_driver(tests/mito.lib/geometry/euclidean_metric_3D.cc)
mito_test_driver(tests/mito.lib/geometry/euclidean_submanifold_metric_2D.cc)
mito_test_driver(tests/mito.lib/geometry/euclidean_submanifold_metric_3D.cc)
mito_test_driver(tests/mito.lib/geometry/induced_metric_segment.cc)
mito_test_driver(tests/mito.lib/geometry/induced_metric_triangle.cc)
mito_test_driver(tests/mito.lib/geometry/arc_length_integration.cc)
mito_test_driver(tests/mito.lib/geometry/induced_metric_non_cartesian.cc)
mito_test_driver(tests/mito.lib/geometry/cube_volume.cc)
mito_test_driver(tests/mito.lib/geometry/metric.cc)
mito_test_driver(tests/mito.lib/geometry/euclidean_metric_space.cc)
mito_test_driver(tests/mito.lib/geometry/polar_metric_space.cc)
mito_test_driver(tests/mito.lib/geometry/spherical_metric_space.cc)

# constraints
mito_test_driver(tests/mito.lib/constraints/dirichlet.cc)

# discrete
mito_test_driver(tests/mito.lib/discrete/point_field.cc)
mito_test_driver(tests/mito.lib/discrete/mesh_field.cc)

# fem
mito_test_driver(tests/mito.lib/fem/block_grad_grad.cc)
mito_test_driver(tests/mito.lib/fem/block_grad_grad_segment.cc)
mito_test_driver(tests/mito.lib/fem/block_grad_grad_embedded_segment.cc)
mito_test_driver(tests/mito.lib/fem/block_grad_grad_embedded_triangle.cc)
mito_test_driver(tests/mito.lib/fem/block_mass.cc)
mito_test_driver(tests/mito.lib/fem/block_mass_segment.cc)
mito_test_driver(tests/mito.lib/fem/block_mass_embedded_segment.cc)
mito_test_driver(tests/mito.lib/fem/block_mass_embedded_triangle.cc)
mito_test_driver(tests/mito.lib/fem/block_algebra.cc)
mito_test_driver(tests/mito.lib/fem/shape_functions_triangle_construction.cc)
mito_test_driver(tests/mito.lib/fem/shape_functions_triangle_p1.cc)
mito_test_driver(tests/mito.lib/fem/shape_functions_triangle_p2.cc)
mito_test_driver(tests/mito.lib/fem/isoparametric_triangle.cc)
mito_test_driver(tests/mito.lib/fem/fem_field.cc)
mito_test_driver(tests/mito.lib/fem/shape_functions_segment_p1.cc)
mito_test_driver(tests/mito.lib/fem/isoparametric_segment.cc)
mito_test_driver(tests/mito.lib/fem/isoparametric_embedded_segment.cc)
mito_test_driver(tests/mito.lib/fem/isoparametric_embedded_triangle.cc)
mito_test_driver(tests/mito.lib/fem/semi_discrete_model_construction.cc)
mito_test_driver(tests/mito.lib/fem/semi_discrete_weakform_compute_block.cc)
mito_test_driver(tests/mito.lib/fem/semi_discrete_weakform_direct_construction.cc)
mito_test_driver(tests/mito.lib/fem/semi_discrete_weakform_duplicate_tags.cc)
mito_test_driver(tests/mito.lib/fem/semi_discrete_weakform_factory.cc)
mito_test_driver(tests/mito.lib/fem/semi_discrete_weakform_get.cc)

if(WITH_PETSC)
    mito_test_driver(tests/mito.lib/fem/semi_discrete_model_matrices.cc)
    mito_test_driver(tests/mito.lib/fem/linear_first_order_problem.cc)
endif()

# io
mito_test_driver(tests/mito.lib/io/summit_mesh_reader_2D.cc)
mito_test_driver(tests/mito.lib/io/summit_mesh_reader_3D.cc)
mito_test_driver(tests/mito.lib/io/summit_mesh_reader_segment_3D.cc)
mito_test_driver(tests/mito.lib/io/summit_to_summit_mesh_2D.cc)

if(WITH_VTK)
    mito_test_driver_pytest_check(tests/mito.lib/io/vtk_mesh_writer_2D.cc)
    mito_test_driver_pytest_check(tests/mito.lib/io/vtk_mesh_writer_3D.cc)
    mito_test_driver_pytest_check(tests/mito.lib/io/vtk_mesh_writer_lattice_3D.cc)
    mito_test_driver_pytest_check(tests/mito.lib/io/vtk_cloud_writer.cc)

    mito_test_driver(tests/mito.lib/io/vtk_cloud_writer_spherical_coordinates.cc)
    mito_test_driver(tests/mito.lib/io/vtk_mesh_writer_polar_coordinates.cc)

    if(WITH_PARALLEL_VTK)
        mito_test_driver_mpi(tests/mito.lib/io/parallel_vtk_cloud_writer.cc 2)
        mito_test_driver_mpi(tests/mito.lib/io/parallel_vtk_mesh_writer.cc 2)
        mito_test_driver_mpi(tests/mito.lib/io/parallel_vtk_mesh_field_writer.cc 2)
        mito_test_driver_mpi(tests/mito.lib/io/parallel_vtk_cloud_field_writer.cc 2)
    endif()
endif()

# tensor
mito_test_driver(tests/mito.lib/tensor/one_forms.cc)
mito_test_driver(tests/mito.lib/tensor/contractions.cc)
mito_test_driver(tests/mito.lib/tensor/wedge_product_forms.cc)
mito_test_driver(tests/mito.lib/tensor/tensor_product_forms.cc)

# fields
mito_test_driver(tests/mito.lib/fields/fields.cc)
mito_test_driver(tests/mito.lib/fields/fields_traits.cc)
mito_test_driver(tests/mito.lib/fields/polar_metric_field.cc)
mito_test_driver(tests/mito.lib/fields/spherical_metric_field.cc)

# manifolds
mito_test_driver(tests/mito.lib/manifolds/manifold_elements_view.cc)
mito_test_driver(tests/mito.lib/manifolds/euclidean_gradient.cc)
mito_test_driver(tests/mito.lib/manifolds/polar_gradient.cc)
mito_test_driver(tests/mito.lib/manifolds/spherical_gradient.cc)
# mito_test_driver(tests/mito.lib/manifolds/surface_half_sphere_cartesian.cc)
# mito_test_driver(tests/mito.lib/manifolds/surface_half_sphere_spherical.cc)

# materials
mito_test_driver(tests/mito.lib/materials/gent.cc)
mito_test_driver(tests/mito.lib/materials/linear_elastic.cc)

# linalg
if(WITH_PETSC)
    mito_test_driver(tests/mito.lib/linalg/petsc_add.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_assembly.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_copy.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_environment.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_ksp.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_matrix.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_matrix_add.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_matrix_algebra.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_matrix_copy.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_matrix_duplicate.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_vector.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_vector_algebra.cc)
    mito_test_driver(tests/mito.lib/linalg/petsc_vector_copy.cc)
endif()

# mesh
mito_test_driver(tests/mito.lib/mesh/ball.cc)
mito_test_driver(tests/mito.lib/mesh/build_mesh.cc)
mito_test_driver(tests/mito.lib/mesh/erase_duplicates.cc)
mito_test_driver(tests/mito.lib/mesh/filter_ball.cc)
mito_test_driver(tests/mito.lib/mesh/tetra_segment_1D.cc)
mito_test_driver(tests/mito.lib/mesh/tetra_triangle_2D.cc)
mito_test_driver(tests/mito.lib/mesh/tetra_triangle_3D.cc)
mito_test_driver(tests/mito.lib/mesh/tetra_tetrahedron_3D.cc)
mito_test_driver(tests/mito.lib/mesh/tetra_zero_subdivisions.cc)
mito_test_driver(tests/mito.lib/mesh/tetra_multiple_subdivisions.cc)
mito_test_driver(tests/mito.lib/mesh/tetra_rectangle_2D.cc)
mito_test_driver(tests/mito.lib/mesh/tetra_cube_3D.cc)
mito_test_driver(tests/mito.lib/mesh/erase_element.cc)
mito_test_driver(tests/mito.lib/mesh/sphere.cc)
mito_test_driver(tests/mito.lib/mesh/half_ball.cc)
mito_test_driver(tests/mito.lib/mesh/disk_polar_cartesian.cc)
mito_test_driver(tests/mito.lib/mesh/disk_change_coordinates.cc)
mito_test_driver(tests/mito.lib/mesh/summit_read_write.cc)

if(WITH_METIS)
    mito_test_driver(tests/mito.lib/mesh/metis_partitioner.cc)
    mito_test_driver(tests/mito.lib/mesh/metis_partitioner_load_mesh.cc)
    mito_test_driver(tests/mito.lib/mesh/metis_partitioner_single_partition.cc)

    if(WITH_MPI)
        mito_test_driver_mpi(tests/mito.lib/mesh/metis_partitioner_mpi.cc 2)
        mito_test_driver_mpi(tests/mito.lib/mesh/metis_partitioner_mpi_load_mesh.cc 2)
    endif()
endif()

# models
mito_test_driver(tests/mito.lib/models/thermal_heat_diffusion_constant_isotropic.cc)

# operators
mito_test_driver(tests/mito.lib/operators/calculus_identities.cc)
mito_test_driver(tests/mito.lib/operators/calculus_scalar_field.cc)
mito_test_driver(tests/mito.lib/operators/calculus_vector_field.cc)
mito_test_driver(tests/mito.lib/operators/gradient_non_square.cc)

# timesteppers
if(WITH_PETSC)
    mito_test_driver(tests/mito.lib/timesteppers/linear_stage_solver.cc)
    mito_test_driver(tests/mito.lib/timesteppers/crank_nicholson_convergence.cc)
    mito_test_driver(tests/mito.lib/timesteppers/implicit_euler_construction.cc)
    mito_test_driver(tests/mito.lib/timesteppers/implicit_euler_set_dt.cc)
    mito_test_driver(tests/mito.lib/timesteppers/implicit_euler_convergence.cc)
    mito_test_driver(tests/mito.lib/timesteppers/sdirk3s3o_convergence.cc)
    mito_test_driver(tests/mito.lib/timesteppers/sdirk3s3o_ode_convergence.cc)
endif()

# topology
mito_test_driver(tests/mito.lib/topology/cell_edges.cc)
mito_test_driver(tests/mito.lib/topology/erase_element_check_vertices.cc)
mito_test_driver(tests/mito.lib/topology/erase_element_check_segments.cc)
mito_test_driver(tests/mito.lib/topology/flip_diagonal.cc)
mito_test_driver(tests/mito.lib/topology/oriented_simplex_segment.cc)
mito_test_driver(tests/mito.lib/topology/oriented_simplex_triangle.cc)
mito_test_driver(tests/mito.lib/topology/tetrahedron.cc)
mito_test_driver(tests/mito.lib/topology/triangle.cc)
mito_test_driver(tests/mito.lib/topology/segment.cc)
mito_test_driver(tests/mito.lib/topology/simplices.cc)

# utilities
mito_test_driver(tests/mito.lib/utilities/repository.cc)
mito_test_driver(tests/mito.lib/utilities/repository_iterator.cc)
mito_test_driver(tests/mito.lib/utilities/segmented_vector.cc)
mito_test_driver(tests/mito.lib/utilities/segmented_vector_erase.cc)
mito_test_driver(tests/mito.lib/utilities/segmented_vector_move.cc)
mito_test_driver(tests/mito.lib/utilities/segmented_vector_iterator.cc)
mito_test_driver(tests/mito.lib/utilities/segmented_vector_subscript.cc)
mito_test_driver(tests/mito.lib/utilities/segmented_vector_print.cc)
mito_test_driver(tests/mito.lib/utilities/shared_pointer.cc)
mito_test_driver(tests/mito.lib/utilities/named_class.cc)
mito_test_driver(tests/mito.lib/utilities/permutation_sign.cc)

# quadrature
mito_test_driver(tests/mito.lib/quadrature/quadrature_parametric_segment.cc)
mito_test_driver(tests/mito.lib/quadrature/quadrature_parametric_triangle.cc)
mito_test_driver(tests/mito.lib/quadrature/quadrature_parametric_tetrahedron.cc)
mito_test_driver(tests/mito.lib/quadrature/quadrature_segment_1D.cc)
mito_test_driver(tests/mito.lib/quadrature/quadrature_segment_2D.cc)
mito_test_driver(tests/mito.lib/quadrature/quadrature_segment_3D.cc)
mito_test_driver(tests/mito.lib/quadrature/quadrature_triangle_2D.cc)
mito_test_driver(tests/mito.lib/quadrature/quadrature_triangle_3D.cc)
mito_test_driver(tests/mito.lib/quadrature/quadrature_square_3D.cc)

# integration
mito_test_driver(tests/mito.lib/integration/divergence_theorem.cc)
mito_test_driver(tests/mito.lib/integration/quadrature_load_mesh_2D.cc)
mito_test_driver(tests/mito.lib/integration/quadrature_flip_segment_3D.cc)

if(${WITH_METIS} AND ${WITH_MPI})
    mito_test_driver_mpi(tests/mito.lib/integration/quadrature_load_mesh_2D_mpi.cc 2)
endif()

if(${WITH_VTK})
    mito_test_driver_pytest_check(tests/mito.lib/integration/write_tetra_mesh_to_vtk.cc)
endif()
