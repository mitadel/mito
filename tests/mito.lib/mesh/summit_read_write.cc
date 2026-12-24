// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
#include <gtest/gtest.h>
#include <mito/io.h>
#include <mito/mesh.h>


// cartesian coordinates in 2D
using coordinates_t = mito::geometry::cartesian<2>::coordinates_t;

// the type of cell
using cell_t = mito::geometry::triangle_t<2>;

// the dimension of the physical space
constexpr int D = coordinates_t::dim;

// the tolerance on coordinates, which the summit writer prints with 15 digits
constexpr double tolerance = 1.e-14;


// the coordinates of the points in {coord_map}
template <class coordMapT>
auto
point_coordinates(const coordMapT & coord_map) -> std::vector<std::array<double, D>>
{
    // collect the coordinates of each point
    std::vector<std::array<double, D>> coordinates;
    for (const auto & [point, coord] : coord_map) {
        std::array<double, D> components;
        for (int d = 0; d < D; ++d) {
            components[d] = coord[d];
        }
        coordinates.push_back(components);
    }

    // all done
    return coordinates;
}


TEST(Mesh, SummitReadWrite)
{
    // read a mesh from a summit mesh file
    std::ifstream fileStream("rectangle.summit");
    auto [mesh, coord_map] = mito::io::summit::reader<cell_t, coordinates_t>(fileStream);

#ifdef WITH_VTK
    // write mesh to vtk file
    mito::io::vtk::grid_writer("rectangle", mesh, coord_map);
#endif

    // write mesh to summit mesh file
    mito::io::summit::writer("rectangle_copy", mesh, coord_map);

    // read the newly written mesh
    std::ifstream copyStream("rectangle_copy.summit");
    auto [mesh_copy, coord_map_copy] = mito::io::summit::reader<cell_t, coordinates_t>(copyStream);

    // erase rectangle copy file
    std::remove("rectangle_copy.summit");

#ifdef WITH_VTK
    // write mesh to vtk file
    mito::io::vtk::grid_writer("rectangle_copy", mesh_copy, coord_map_copy);
#endif

    // the copy has as many cells as the original
    EXPECT_EQ(mesh.nCells(), mesh_copy.nCells());

    // the coordinates of the points of the original and of the copy
    auto coordinates = point_coordinates(coord_map);
    auto coordinates_copy = point_coordinates(coord_map_copy);

    // the copy has as many points as the original
    ASSERT_EQ(std::size(coordinates), std::size(coordinates_copy));

    // each point of the original has a point of the copy at the same coordinates, up to
    // {tolerance}
    for (const auto & coord : coordinates) {
        // whether {coord_copy} matches {coord} in every component
        auto same_coordinates = [&coord](const auto & coord_copy) {
            for (int d = 0; d < D; ++d) {
                if (std::abs(coord[d] - coord_copy[d]) >= tolerance) {
                    return false;
                }
            }
            return true;
        };
        // some point of the copy matches
        EXPECT_TRUE(std::ranges::any_of(coordinates_copy, same_coordinates));
    }
}


// end of file
