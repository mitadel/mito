// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::geometry {

    // class metric space
    template <coordinates_c coordsT>
    class MetricSpace;

    // class coordinate map
    template <coordinates_c coordT>
    class CoordinateMap;

    // concept of a coordinate map
    template <class F>
    concept coordinate_map_c = requires(F c) {
        // require that F only binds to {CoordinateMap} specializations
        []<coordinates_c coordT>(const CoordinateMap<coordT> &) {
        }(c);
    };

    // class point
    template <int D>
    class Point;

    // reference simplex
    template <int N>
    class ReferenceSimplex;

    // class geometric simplex
    template <int N, int D>
    requires((N >= 0) && (N <= D) && (D > 0))
    class GeometricSimplex;

    // concept of a geometric simplex
    template <class F>
    concept geometric_simplex_c = requires(F c) {
        // require that F only binds to {GeometricSimplex} specializations
        []<int N, int D>(const GeometricSimplex<N, D> &) {
        }(c);
    };

    // concept of a geometric segment (geometric simplex with order 1)
    template <class F>
    concept geometric_segment_c = geometric_simplex_c<F> && F::order == 1;

    // concept of a geometric triangle (geometric simplex with order 2)
    template <class F>
    concept geometric_triangle_c = geometric_simplex_c<F> && F::order == 2;

    // concept of a geometric tetrahedron (geometric simplex with order 3)
    template <class F>
    concept geometric_tetrahedron_c = geometric_simplex_c<F> && F::order == 3;

    // class point cloud
    template <int D>
    class PointCloud;

    // concept of a point cloud
    template <class F>
    concept point_cloud_c = requires(F c) {
        // require that F only binds to {PointCloud} specializations
        []<int D>(const PointCloud<D> &) {
        }(c);
    };

    // concept of a coordinate system: a way of describing locations in space by numbers, such as
    // {cartesian<D>}, {polar} or {spherical}
    // NOTE: the glossary's coordinate system also comes with its coordinate functions and basis;
    // the concept does not require them yet, pending the choice between coordinate basis and
    // orthonormal frame (#139)
    template <class F>
    concept coordinate_system_c =
        // require that F publishes its type of coordinates
        coordinates_c<typename F::coordinates_t>
        // and its dimension, which is that of its coordinates
        && (F::dim == F::coordinates_t::dim)
        // and a factory for a set of coordinates from a brace-enclosed list of {dim} numbers
        && requires(tensor::scalar_t (&&coords)[F::dim]) {
               { F::coordinates(std::move(coords)) } -> std::same_as<typename F::coordinates_t>;
           };

    // concept of a metric compatible with a given coordinate system
    template <class metricT, class coordsT>
    concept compatible_metric_c =
        coordinates_c<coordsT> && requires(const metricT & g, const coordsT & x) {
            { g(x) };
        };
}


// end of file
