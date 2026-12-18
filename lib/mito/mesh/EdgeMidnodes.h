// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::mesh {

    // the midpoint nodes of the edges split during a refinement, so that every cell sharing an
    // edge gets the same node at its midpoint and the refined mesh stays conforming
    template <geometry::coordinates_c coordT>
    class EdgeMidnodes {
      private:
        // the spatial dimension
        static constexpr int D = coordT::dim;

      public:
        // the node type
        using node_type = geometry::node_t<D>;

      public:
        // constructor
        explicit EdgeMidnodes(geometry::coordinate_system_t<coordT> & coordinate_system) :
            _coordinate_system(coordinate_system)
        {}

        // return the node at the midpoint of the edge {node_a}-{node_b}, creating it the first
        // time the edge is seen (in either orientation)
        auto midnode(const node_type & node_a, const node_type & node_b) -> node_type
        {
            // key the edge by its unordered pair of nodes (nodes are ordered by identity, not by
            // position)
            auto edge = std::pair<node_type, node_type>(std::minmax(node_a, node_b));

            // if the midpoint of this edge already has a node, reuse it
            if (auto found = _midnodes.find(edge); found != _midnodes.end()) {
                return found->second;
            }

            // otherwise, create a new node at the midpoint and remember it
            auto node = geometry::node(
                _coordinate_system, _coordinate_system.midpoint(node_a->point(), node_b->point()));
            _midnodes.emplace(edge, node);

            // all done
            return node;
        }

      private:
        // the coordinate system where the midpoints are placed
        geometry::coordinate_system_t<coordT> & _coordinate_system;
        // the map from each edge (its nodes, sorted) to its midpoint node
        std::map<std::pair<node_type, node_type>, node_type> _midnodes;
    };
}


// end of file
