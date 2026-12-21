// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::geometry {

    // the polar coordinate system in 2D
    struct polar {

        // polar coordinates
        using coordinates_t = polar_coordinates_t;

        // the dimension of the coordinate system
        static constexpr int dim = coordinates_t::dim;

        // factory for polar coordinates
        static constexpr auto coordinates(mito::tensor::scalar_t (&&coord)[2])
        {
            return geometry::coordinates<coordinates_t>(std::move(coord));
        }

        // the function extracting the {r} coordinate from a polar coordinate set
        static constexpr auto r = functions::component<coordinates_t, 0>;

        // the function extracting the {theta} coordinate from a polar coordinate set
        static constexpr auto theta = functions::component<coordinates_t, 1>;

        // the basis for vector fields (e_r)
        static constexpr auto e_r = basis<coordinates_t>::template e<0>();

        // the basis for vector fields (e_theta)
        static constexpr auto e_theta = basis<coordinates_t>::template e<1>();
    };

}


// end of file
