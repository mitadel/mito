// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito.h>


// cartesian coordinates in 3D
using coordinates_t = mito::geometry::cartesian<3>::coordinates_t;


TEST(VtkWriter, WriteTetraMeshToVtk)
{
    // the coordinate map
    auto coord_map = mito::geometry::coordinate_map<coordinates_t>();

    // an empty mesh of simplicial topology in 3D
    auto mesh = mito::mesh::mesh<mito::geometry::tetrahedron_t<3>>();

    // vertices for one single tetrahedron
    auto node_0 = mito::geometry::node(coord_map, { 0.0, 0.0, 0.0 });
    auto node_1 = mito::geometry::node(coord_map, { 1.0, 0.0, 0.0 });
    auto node_2 = mito::geometry::node(coord_map, { 0.0, 1.0, 0.0 });
    auto node_3 = mito::geometry::node(coord_map, { 0.0, 0.0, 1.0 });

    // insert tetrahedron in the mesh
    mesh.insert({ node_0, node_1, node_2, node_3 });

    // use tetra
    auto tetra_mesh = mito::mesh::tetra(mesh, coord_map);

    // write mesh to vtk file
    mito::io::vtk::grid_writer("tetra_output", tetra_mesh, coord_map).write();
}