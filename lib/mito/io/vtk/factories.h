// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::io::vtk {

    // vtk mesh writer factory
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    auto grid_writer(std::string filename, const meshT & mesh, const coordMapT & coord_map)
    {
        return mesh_writer_t<meshT, coordMapT>(filename, mesh, coord_map);
    }

    // vtk point cloud writer factory
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    auto grid_writer(std::string filename, const cloudT & cloud, const coordMapT & coord_map)
    {
        return cloud_writer_t<cloudT, coordMapT>(filename, cloud, coord_map);
    }

    // vtk node writer factory
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    auto grid_writer(std::string filename, const functionSpaceT & node, const coordMapT & coord_map)
    {
        return node_writer_t<functionSpaceT, coordMapT>(filename, node, coord_map);
    }

    // vtk mesh field writer factory
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    auto field_writer(std::string filename, const meshT & mesh, const coordMapT & coord_map)
    {
        return field_writer_t<mesh_writer_t<meshT, coordMapT>, coordMapT>(
            filename, mesh, coord_map);
    }

    // vtk point cloud field writer factory
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    auto field_writer(std::string filename, const cloudT & cloud, const coordMapT & coord_map)
    {
        return field_writer_t<cloud_writer_t<cloudT, coordMapT>, coordMapT>(
            filename, cloud, coord_map);
    }

    // vtk node field writer factory
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    auto field_writer(
        std::string filename, const functionSpaceT & node, const coordMapT & coord_map)
    {
        return field_writer_t<node_writer_t<functionSpaceT, coordMapT>, coordMapT>(
            filename, node, coord_map);
    }

#ifdef WITH_PARALLEL_VTK
    // parallel vtk mesh writer factory
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    auto parallel_grid_writer(std::string filename, const meshT & mesh, const coordMapT & coord_map)
    {
        return parallel_mesh_writer_t<meshT, coordMapT>(filename, mesh, coord_map);
    }

    // parallel vtk point cloud writer factory
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    auto parallel_grid_writer(
        std::string filename, const cloudT & cloud, const coordMapT & coord_map)
    {
        return parallel_cloud_writer_t<cloudT, coordMapT>(filename, cloud, coord_map);
    }

    // parallel vtk node writer factory
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    auto parallel_grid_writer(
        std::string filename, const functionSpaceT & node, const coordMapT & coord_map)
    {
        return parallel_node_writer_t<functionSpaceT, coordMapT>(filename, node, coord_map);
    }

    // parallel vtk mesh field writer factory
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    auto parallel_field_writer(
        std::string filename, const meshT & mesh, const coordMapT & coord_map)
    {
        return field_writer_t<parallel_mesh_writer_t<meshT, coordMapT>, coordMapT>(
            filename, mesh, coord_map);
    }

    // parallel vtk point cloud field writer factory
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    auto parallel_field_writer(
        std::string filename, const cloudT & cloud, const coordMapT & coord_map)
    {
        return field_writer_t<parallel_cloud_writer_t<cloudT, coordMapT>, coordMapT>(
            filename, cloud, coord_map);
    }

    // parallel vtk node field writer factory
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    auto parallel_field_writer(
        std::string filename, const functionSpaceT & node, const coordMapT & coord_map)
    {
        return field_writer_t<parallel_node_writer_t<functionSpaceT, coordMapT>, coordMapT>(
            filename, node, coord_map);
    }

#endif    // WITH_PARALLEL_VTK
}


// end of file
