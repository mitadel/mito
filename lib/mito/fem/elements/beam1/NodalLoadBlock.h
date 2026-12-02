// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::fem::blocks {

    template <
        class finiteElementT, fields::scalar_field_c forcefieldT,
        fields::scalar_field_c momentfieldT>

    class NodalLoadBlock {

      public:
        // my finite element type
        using element_type = finiteElementT;


        // my elementary shape
        using elementary_shape = tensor::vector_t<element_type::n_nodes>;

        // the type of the coefficient fields
        using force_field_type = forcefieldT;
        using moment_field_type = momentfieldT;


      public:
        // constructor
        NodalLoadBlock(const force_field_type & forcefield, const moment_field_type & momentfield) :
            _forcefield(forcefield),
            _momentfield(momentfield)
        {}

      public:
        // compute the elementary contribution of this block
        template <class elementT>
        requires element_of_type_c<elementT, element_type>
        auto compute(const elementT & element) const -> elementary_shape
        {
            // the parametric coordinates type
            using parametric_coordinates_type = typename elementT::parametric_coordinates_type;

            // the local coordinates of the nodal points
            auto xi0 = parametric_coordinates_type{ 0.0 };
            auto xi1 = parametric_coordinates_type{ 1.0 };

            // the global coordinates of the local points
            auto x0 = element.parametrization()(xi0);
            auto x1 = element.parametrization()(xi1);

            auto force = elementary_shape{ 0.0, 0.0, 0.0, 0.0 };

            force[0] = _forcefield(x0);
            force[1] = _momentfield(x0);
            force[2] = _forcefield(x1);
            force[3] = _momentfield(x1);


            return force;
        }

      private:
        // the nodal load fields
        force_field_type _forcefield;
        moment_field_type _momentfield;
    };
}

// namespace mito


// end of file
