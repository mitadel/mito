// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::fem {

    // discretizer specialization for {IsoparametricTriangleP1} with continuous Galerkin
    template <int D>
    struct Discretizer<
        isoparametric_finite_element_t<geometry::triangle_t<D>, 1>, discretization_t::CG> {
        template <
            typename manifoldT, typename constraintsT, typename connectivity_table_type,
            typename map_type, typename constrained_nodes_type>
        static void apply(
            const manifoldT & manifold, const constraintsT & constraints,
            connectivity_table_type & connectivity, map_type & node_map,
            constrained_nodes_type & constrained_nodes)
        {
            // the finite element type
            using finite_element_type = isoparametric_finite_element_t<geometry::triangle_t<D>, 1>;

            // the discretization node type
            using discretization_node_type = typename finite_element_type::discretization_node_type;

            // the connectivity type
            using connectivity_type = typename finite_element_type::connectivity_type;

            // loop on the elements of the manifold
            for (const auto & element : manifold.elements()) {

                // access the underlying cell of the element
                const auto & cell = element.cell();

                // get the nodes of the cell
                const auto & nodes = cell.nodes();

                // add the nodes to the map (if the mesh node is already present in the map,
                // then the present discretization node is used)
                auto node_0 =
                    node_map.insert({ nodes[0], discretization_node_type() }).first->second;
                auto node_1 =
                    node_map.insert({ nodes[1], discretization_node_type() }).first->second;
                auto node_2 =
                    node_map.insert({ nodes[2], discretization_node_type() }).first->second;

                // create a finite element for each cell and add it to the pile
                connectivity.emplace(
                    cell.simplex().id(), connectivity_type{ node_0, node_1, node_2 });
            }

            // populate the constrained nodes
            for (const auto & cell : constraints.domain().cells()) {
                for (const auto & node : cell.nodes()) {
                    // get the discretization node associated with the mesh node from the map
                    auto it = node_map.find(node);
                    // add the node to the constrained nodes
                    constrained_nodes.insert(it->second);
                }
            }

            // all done
            return;
        }
    };
}

// end of file
