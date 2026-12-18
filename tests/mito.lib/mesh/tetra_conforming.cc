// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <set>
#include <mito/mesh.h>


// count the distinct nodes of a mesh
template <class cellT>
auto count_nodes(const mito::mesh::mesh_t<cellT> & mesh) -> int
{
    std::set<mito::geometry::node_t<cellT::dim>> nodes;
    mito::mesh::get_nodes(mesh, nodes);
    return std::size(nodes);
}


TEST(Tetra, ConformingTwoTriangles)
{
    // cartesian coordinates in 2D
    using coordinates_t = mito::geometry::cartesian<2>::coordinates_t;

    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    // the corners of the unit square
    auto node_0 = mito::geometry::node(coord_system, { 0.0, 0.0 });
    auto node_1 = mito::geometry::node(coord_system, { 1.0, 0.0 });
    auto node_2 = mito::geometry::node(coord_system, { 1.0, 1.0 });
    auto node_3 = mito::geometry::node(coord_system, { 0.0, 1.0 });

    // split the unit square into two triangles sharing the diagonal 0->2
    auto mesh = mito::mesh::mesh<mito::geometry::triangle_t<2>>();
    mesh.insert({ node_0, node_1, node_2 });
    mesh.insert({ node_0, node_2, node_3 });

    // refine once
    auto refined = mito::mesh::tetra(mesh, coord_system, 1);

    // a 3x3 grid of nodes, with the diagonal midpoint shared by both triangles
    EXPECT_EQ(count_nodes(refined), 9);
    // two boundary segments per side of the square, none on the diagonal
    EXPECT_EQ(mito::mesh::boundary_size(refined), 8);
}


TEST(Tetra, ConformingTriangleTwoRefinements)
{
    // cartesian coordinates in 2D
    using coordinates_t = mito::geometry::cartesian<2>::coordinates_t;

    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    // a single triangle
    auto node_0 = mito::geometry::node(coord_system, { 0.0, 0.0 });
    auto node_1 = mito::geometry::node(coord_system, { 1.0, 0.0 });
    auto node_2 = mito::geometry::node(coord_system, { 0.0, 1.0 });
    auto mesh = mito::mesh::mesh<mito::geometry::triangle_t<2>>();
    mesh.insert({ node_0, node_1, node_2 });

    // refine twice
    auto refined = mito::mesh::tetra(mesh, coord_system, 2);

    // 5 + 4 + 3 + 2 + 1 nodes in a triangular grid with 4 segments per side
    EXPECT_EQ(count_nodes(refined), 15);
    // 4 boundary segments per side of the triangle
    EXPECT_EQ(mito::mesh::boundary_size(refined), 12);
}


TEST(Tetra, ConformingTwoTetrahedraTwoRefinements)
{
    // cartesian coordinates in 3D
    using coordinates_t = mito::geometry::cartesian<3>::coordinates_t;

    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    // two tetrahedra on either side of the face {0, 1, 2}
    auto node_0 = mito::geometry::node(coord_system, { 0.0, 0.0, 0.0 });
    auto node_1 = mito::geometry::node(coord_system, { 1.0, 0.0, 0.0 });
    auto node_2 = mito::geometry::node(coord_system, { 0.0, 1.0, 0.0 });
    auto node_3 = mito::geometry::node(coord_system, { 0.0, 0.0, 1.0 });
    auto node_4 = mito::geometry::node(coord_system, { 0.0, 0.0, -1.0 });
    auto mesh = mito::mesh::mesh<mito::geometry::tetrahedron_t<3>>();
    mesh.insert({ node_0, node_1, node_2, node_3 });
    mesh.insert({ node_0, node_2, node_1, node_4 });

    // refine twice
    auto refined = mito::mesh::tetra(mesh, coord_system, 2);

    // 35 nodes per tetrahedron (4 segments per edge), minus the 15 on the shared face
    EXPECT_EQ(count_nodes(refined), 55);
    // 16 boundary triangles on each of the 6 outer faces, none on the shared face
    EXPECT_EQ(mito::mesh::boundary_size(refined), 96);
}


TEST(Tetra, ConformingTwoSegmentsTwoRefinements)
{
    // cartesian coordinates in 1D
    using coordinates_t = mito::geometry::cartesian<1>::coordinates_t;

    // the coordinate system
    auto coord_system = mito::geometry::coordinate_system<coordinates_t>();

    // two segments sharing node 1
    auto node_0 = mito::geometry::node(coord_system, { 0.0 });
    auto node_1 = mito::geometry::node(coord_system, { 1.0 });
    auto node_2 = mito::geometry::node(coord_system, { 2.0 });
    auto mesh = mito::mesh::mesh<mito::geometry::segment_t<1>>();
    mesh.insert({ node_0, node_1 });
    mesh.insert({ node_1, node_2 });

    // refine twice
    auto refined = mito::mesh::tetra(mesh, coord_system, 2);

    // 4 segments per original segment, sharing node 1
    EXPECT_EQ(count_nodes(refined), 9);
    // only the two end nodes are on the boundary
    EXPECT_EQ(mito::mesh::boundary_size(refined), 2);
}


// end of file
