// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::geometry {

    // the spherical coordinate system in 3D
    struct spherical {

        // spherical coordinates
        using coordinates_t = spherical_coordinates_t;

        // the dimension of the coordinate system
        static constexpr int dim = coordinates_t::dim;

        // factory for spherical coordinates
        static constexpr auto coordinates(mito::tensor::scalar_t (&&coord)[3])
        {
            return geometry::coordinates<coordinates_t>(std::move(coord));
        }

        // the function extracting the {r} coordinate from a spherical coordinate set
        static constexpr auto r = functions::component<coordinates_t, 0>;

        // the function extracting the {theta} coordinate from a spherical coordinate set
        static constexpr auto theta = functions::component<coordinates_t, 1>;

        // the function extracting the {phi} coordinate from a spherical coordinate set
        static constexpr auto phi = functions::component<coordinates_t, 2>;

        // the basis for vector fields (e_r)
        static constexpr auto e_r = basis<coordinates_t>::template e<0>();

        // the basis for vector fields (e_theta)
        static constexpr auto e_theta = basis<coordinates_t>::template e<1>();

        // the basis for vector fields (e_phi)
        static constexpr auto e_phi = basis<coordinates_t>::template e<2>();
    };

}


// end of file
