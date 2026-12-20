// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::io::vtk {

    // mesh writer alias
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    using mesh_writer_t = MeshVTKWriter<meshT, coordMapT, GridVTKWriter<meshT::dim>>;

    // point cloud writer alias
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    using cloud_writer_t = PointCloudVTKWriter<cloudT, coordMapT, GridVTKWriter<cloudT::dim>>;

    // node writer alias
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    using node_writer_t =
        NodeVTKWriter<functionSpaceT, coordMapT, GridVTKWriter<functionSpaceT::dim>>;

    // field writer alias
    template <class gridWriterT, geometry::coordinate_map_c coordMapT>
    using field_writer_t = FieldVTKWriter<gridWriterT, coordMapT>;

    // vtk mesh writer factory
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    auto grid_writer(std::string filename, const meshT & mesh, const coordMapT & coord_map);

    // point cloud writer factory
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    auto grid_writer(std::string filename, const cloudT & cloud, const coordMapT & coord_map);

    // node writer factory
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    auto grid_writer(
        std::string filename, const functionSpaceT & function_space, const coordMapT & coord_map);

    // vtk mesh field writer factory
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    auto field_writer(std::string filename, const meshT & mesh, const coordMapT & coord_map);

    // point cloud field writer factory
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    auto field_writer(std::string filename, const cloudT & cloud, const coordMapT & coord_map);

    // node field writer factory
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    auto field_writer(
        std::string filename, const functionSpaceT & function_space, const coordMapT & coord_map);

#ifdef WITH_PARALLEL_VTK
    // parallel mesh writer alias
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    using parallel_mesh_writer_t =
        MeshVTKWriter<meshT, coordMapT, ParallelGridVTKWriter<meshT::dim>>;

    // parallel point cloud writer alias
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    using parallel_cloud_writer_t =
        PointCloudVTKWriter<cloudT, coordMapT, ParallelGridVTKWriter<cloudT::dim>>;

    // parallel node writer alias
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    using parallel_node_writer_t =
        NodeVTKWriter<functionSpaceT, coordMapT, ParallelGridVTKWriter<functionSpaceT::dim>>;

    // parallel vtk mesh writer factory
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    auto parallel_grid_writer(
        std::string filename, const meshT & mesh, const coordMapT & coord_map);

    // parallel point cloud writer factory
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    auto parallel_grid_writer(
        std::string filename, const cloudT & cloud, const coordMapT & coord_map);

    // parallel node writer factory
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    auto parallel_node_writer(
        std::string filename, const functionSpaceT & function_space, const coordMapT & coord_map);

    // parallel vtk mesh field writer factory
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    auto parallel_field_writer(
        std::string filename, const meshT & mesh, const coordMapT & coord_map);

    // parallel point cloud field writer factory
    template <geometry::point_cloud_c cloudT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<cloudT, coordMapT>)
    auto parallel_field_writer(
        std::string filename, const cloudT & cloud, const coordMapT & coord_map);

    // parallel node field writer factory
    template <fem::function_space_c functionSpaceT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<functionSpaceT, coordMapT>)
    auto parallel_field_writer(
        std::string filename, const functionSpaceT & function_space, const coordMapT & coord_map);

#endif    // WITH_PARALLEL_VTK

}


// end of file
