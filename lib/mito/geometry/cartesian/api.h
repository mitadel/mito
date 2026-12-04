// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::geometry {

    // cartesian geometry in dimension {D}
    template <int D>
    struct cartesian;

    // cartesian geometry in 1D Euclidean space
    template <>
    struct cartesian<1> {

        // the type of cartesian coordinates in 1D
        using coordinates_t = cartesian_coordinates_t<1>;

        // the Euclidean metric tensor field
        static constexpr auto euclidean_metric = geometry::euclidean_metric<coordinates_t>::field();

        // factory for cartesian coordinates
        static constexpr auto coordinates(mito::tensor::scalar_t (&&coord)[1])
        {
            return geometry::coordinates<coordinates_t>(std::move(coord));
        }

        // the function extracting the 0-th coordinate from a cartesian coordinate set
        static constexpr auto x = functions::component<coordinates_t, 0>;

        // the basis for vector fields (e_0)
        static constexpr auto e_x = basis<coordinates_t>::template e<0>();

        // the basis for tensor fields (e_00)
        static constexpr auto e_xx = basis<coordinates_t>::template e<0, 0>();
    };

    // cartesian geometry in 2D Euclidean space
    template <>
    struct cartesian<2> {

        // the type of cartesian coordinates in 2D
        using coordinates_t = cartesian_coordinates_t<2>;

        // the Euclidean metric tensor field
        static constexpr auto euclidean_metric = geometry::euclidean_metric<coordinates_t>::field();

        // factory for cartesian coordinates
        static constexpr auto coordinates(mito::tensor::scalar_t (&&coord)[2])
        {
            return geometry::coordinates<coordinates_t>(std::move(coord));
        }

        // the function extracting the 0-th coordinate from a cartesian coordinate set
        static constexpr auto x = functions::component<coordinates_t, 0>;

        // the function extracting the 1-st coordinate from a cartesian coordinate set
        static constexpr auto y = functions::component<coordinates_t, 1>;

        // the basis for vector fields (e_0)
        static constexpr auto e_x = basis<coordinates_t>::template e<0>();

        // the basis for vector fields (e_1)
        static constexpr auto e_y = basis<coordinates_t>::template e<1>();

        // the basis for tensor fields (e_00)
        static constexpr auto e_xx = basis<coordinates_t>::template e<0, 0>();

        // the basis for tensor fields (e_01)
        static constexpr auto e_xy = basis<coordinates_t>::template e<0, 1>();

        // the basis for tensor fields (e_10)
        static constexpr auto e_yx = basis<coordinates_t>::template e<1, 0>();

        // the basis for tensor fields (e_11)
        static constexpr auto e_yy = basis<coordinates_t>::template e<1, 1>();
    };

    // cartesian geometry in 3D Euclidean space
    template <>
    struct cartesian<3> {

        // the type of cartesian coordinates in 3D
        using coordinates_t = cartesian_coordinates_t<3>;

        // the Euclidean metric tensor field
        static constexpr auto euclidean_metric = geometry::euclidean_metric<coordinates_t>::field();

        // factory for cartesian coordinates
        static constexpr auto coordinates(mito::tensor::scalar_t (&&coord)[3])
        {
            return geometry::coordinates<coordinates_t>(std::move(coord));
        }

        // the function extracting the 0-th coordinate from a cartesian coordinate set
        static constexpr auto x = functions::component<coordinates_t, 0>;

        // the function extracting the 1-st coordinate from a cartesian coordinate set
        static constexpr auto y = functions::component<coordinates_t, 1>;

        // the function extracting the 2-nd coordinate from a cartesian coordinate set
        static constexpr auto z = functions::component<coordinates_t, 2>;

        // the basis for vector fields (e_0)
        static constexpr auto e_x = basis<coordinates_t>::template e<0>();

        // the basis for vector fields (e_1)
        static constexpr auto e_y = basis<coordinates_t>::template e<1>();

        // the basis for vector fields (e_2)
        static constexpr auto e_z = basis<coordinates_t>::template e<2>();

        // the basis for tensor fields (e_00)
        static constexpr auto e_xx = basis<coordinates_t>::template e<0, 0>();

        // the basis for tensor fields (e_01)
        static constexpr auto e_xy = basis<coordinates_t>::template e<0, 1>();

        // the basis for tensor fields (e_02)
        static constexpr auto e_xz = basis<coordinates_t>::template e<0, 2>();

        // the basis for tensor fields (e_10)
        static constexpr auto e_yx = basis<coordinates_t>::template e<1, 0>();

        // the basis for tensor fields (e_11)
        static constexpr auto e_yy = basis<coordinates_t>::template e<1, 1>();

        // the basis for tensor fields (e_12)
        static constexpr auto e_yz = basis<coordinates_t>::template e<1, 2>();

        // the basis for tensor fields (e_20)
        static constexpr auto e_zx = basis<coordinates_t>::template e<2, 0>();

        // the basis for tensor fields (e_21)
        static constexpr auto e_zy = basis<coordinates_t>::template e<2, 1>();

        // the basis for tensor fields (e_22)
        static constexpr auto e_zz = basis<coordinates_t>::template e<2, 2>();
    };
}


// end of file
