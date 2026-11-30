#pragma once


namespace mito::fem {

    class ShapeSegmentHermite {

      public:
        // the reference element
        using reference_element_type = geometry::reference_segment_t;
        // the number of shape functions
        static constexpr int N = 4;

      private:
        // linear shape functions on the reference segment in parametric coordinates
        static constexpr auto xi_0 = reference_element_type::xi<0>;
        static constexpr auto xi_1 = reference_element_type::xi<1>;

        // linear shape functions on the segment
        static constexpr auto phi_0 = (xi_0 * xi_0) * (xi_1 * 2 + 1);
        static constexpr auto phi_1 = (xi_0 * xi_0) * (xi_1);
        static constexpr auto phi_2 = (xi_1 * xi_1) * (1 + 2 * xi_0);
        static constexpr auto phi_3 = -xi_0 * (xi_1 * xi_1);

        // the shape functions
        static constexpr auto phi = std::make_tuple(phi_0, phi_1, phi_2, phi_3);

        // the gradients of the shape functions
        static constexpr auto dphi1 = std::make_tuple(
            functions::derivative<0>(phi_0), functions::derivative<0>(phi_1),
            functions::derivative<0>(phi_2), functions::derivative<0>(phi_3));

        static constexpr auto dphi2 = std::make_tuple(
            functions::derivative<0>(functions::derivative<0>(phi_0)),
            functions::derivative<0>(functions::derivative<0>(phi_1)),
            functions::derivative<0>(functions::derivative<0>(phi_2)),
            functions::derivative<0>(functions::derivative<0>(phi_3)));

      public:
        // get the a-th shape function as a function of parametric coordinates
        template <int a>
        requires(a >= 0 && a < N)
        constexpr auto shape() const
        {
            // return the a-th shape function
            return std::get<a>(phi);
        }

        // get the a-th shape function's derivative as a function of parametric coordinates
        template <int a>
        requires(a >= 0 && a < N)
        constexpr auto dshape1() const
        {
            // return the a-th shape function's gradient
            return std::get<a>(dphi1);
        }

        // get the a-th shape function's second derivative as a function of parametric coordinates
        template <int a>
        requires(a >= 0 && a < N)
        constexpr auto dshape2() const
        {
            // return the a-th shape function's second gradient
            return std::get<a>(dphi2);
        }
    };
}

// namespace mito


// end of file
