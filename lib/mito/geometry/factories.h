// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::geometry {

    // factory for coordinate map
    template <coordinates_c coordT>
    constexpr auto coordinate_map()
    {
        return coordinate_map_t<coordT>();
    }

    // factory converting a coordinate map in coordinates {coordT1} to coordinates {coordT2}: the
    // points stay the same, their coordinates change
    template <coordinates_c coordT2, coordinates_c coordT1>
    constexpr auto coordinate_map(const coordinate_map_t<coordT1> & coord_map)
        -> coordinate_map_t<coordT2>
    {
        return coordinate_map_t<coordT2>(coord_map);
    }

    // point cloud factory
    template <int D>
    auto point_cloud() -> point_cloud_t<D> &
    {
        return utilities::Singleton<point_cloud_t<D>>::GetInstance();
    }

    // node factory: a new point in the point cloud bound to a new vertex, with no coordinates
    template <int D>
    constexpr auto node() -> node_t<D>
    {
        // instantiate a point in the point cloud
        auto point = point_cloud<D>().point();
        // instantiate a vertex
        auto vertex = topology::vertex();
        // instantiate a node binding a vertex to a point
        return node_t<D>(vertex, point);
    }

    // node factory recording the coordinates {coords} of the point of the new node in
    // {coordinate_map}
    // NOTE: kept for existing callers; new code creates the node with {node<D>()} and records the
    // coordinates of its point with {coordinate_map.insert}
    template <coordinates_c coordT>
    constexpr auto node(coordinate_map_t<coordT> & coordinate_map, const coordT & coords)
        -> node_t<coordT::dim>
    {
        // instantiate a node
        auto new_node = node<coordT::dim>();
        // record the coordinates of its point
        coordinate_map.insert(new_node->point(), coords);
        // all done
        return new_node;
    }

    // segment factory
    template <int D>
    constexpr auto segment(const node_t<D> & node_0, const node_t<D> & node_1)
        -> geometric_simplex_t<1, D>
    requires(D >= 1)
    {
        // all done
        return geometric_simplex_t<1, D>({ node_0, node_1 });
    }

    // triangle factory
    template <int D>
    constexpr auto triangle(
        const node_t<D> & node_0, const node_t<D> & node_1, const node_t<D> & node_2)
        -> geometric_simplex_t<2, D>
    requires(D >= 2)
    {
        // all done
        return geometric_simplex_t<2, D>({ node_0, node_1, node_2 });
    }

    // tetrahedron factory
    template <int D>
    constexpr auto tetrahedron(
        const node_t<D> & node_0, const node_t<D> & node_1, const node_t<D> & node_2,
        const node_t<D> & node_3) -> geometric_simplex_t<3, D>
    requires(D >= 3)
    {
        // all done
        return geometric_simplex_t<3, D>({ node_0, node_1, node_2, node_3 });
    }
}


// end of file
