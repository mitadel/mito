// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::fem::blocks {

    template <
        class finiteElementT, class quadratureRuleT, fields::scalar_field_c bendingFieldT,
        fields::scalar_field_c shearFieldT>
    class TimoshenkoStiffnessBlock {

      public:
        // my finite element type
        using element_type = finiteElementT;
        // my quadrature rule
        using quadrature_rule_type = quadratureRuleT;
        // my elementary shape
        using elementary_shape = tensor::matrix_t<element_type::n_nodes>;

        // the type of the bending field
        using bending_field_type = bendingFieldT;
        // the type of the shear field
        using shear_field_type = shearFieldT;

      public:
        // constructor
        TimoshenkoStiffnessBlock(
            const bending_field_type & bendingfield, const shear_field_type & shearfield) :
            _bendingfield(bendingfield),
            _shearfield(shearfield)
        {}

      public:
        // compute the elementary contribution of this block
        template <class elementT>
        requires(element_of_type_c<elementT, element_type>)
        auto compute(const elementT & element) const -> elementary_shape
        {
            // the parametric coordinates type
            using parametric_coordinates_type = typename elementT::parametric_coordinates_type;

            // the elementary matrix
            return manifolds::cell_integrator<quadrature_rule_type>(element.element())
                .integrate(mito::functions::function([&](const parametric_coordinates_type & xi) {
                    // the elementary contribution at quadrature point {xi}
                    elementary_shape elementary_matrix{};

                    // the number of nodes per element
                    constexpr int n_nodes = element_type::n_nodes;

                    // the coordinates of the quadrature point
                    auto x = element.parametrization()(xi);

                    // evaluate the bending field at the quadrature point
                    auto bendingfield = _bendingfield(x);
                    // evaluate the shear field at the quadrature point
                    auto shearfield = _shearfield(x);

                    // loop on the nodes of the element
                    tensor::constexpr_for_1<n_nodes>([&]<int a>() {
                        // evaluate the element's a-th bending tensor entry at {xi}
                        const auto phi_b_a = element.template bending<a>()(xi);
                        // evaluate the element's a-th shear tensor entry at {xi}
                        const auto phi_s_a = element.template shear<a>()(xi);
                        // loop on the nodes of the element
                        tensor::constexpr_for_1<n_nodes>([&]<int b>() {
                            // evaluate the element's b-th bending tensor entry at {xi}
                            const auto phi_b_b = element.template bending<b>()(xi);
                            // evaluate the element's a-th shear tensor entry at {xi}
                            const auto phi_s_b = element.template shear<b>()(xi);
                            // populate the elementary contribution to the matrix
                            elementary_matrix[{ a, b }] =
                                bendingfield * phi_b_a * phi_b_b + shearfield * phi_s_a * phi_s_b;
                        });
                    });

                    // all done
                    return elementary_matrix;
                }));
        }

      private:
        // the bending and shear fields
        bending_field_type _bendingfield;
        shear_field_type _shearfield;
    };

}    // namespace mito


// end of file
