// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::fem::blocks {

    // nodal load vector block factory
    template <
        class elementT, fields::scalar_field_c forcefieldT, fields::scalar_field_c momentfieldT>
    constexpr auto nodal_load(const forcefieldT & force, const momentfieldT & moment);

    // timoshenko stiffness matrix factory
    template <
        class elementT, int doe = 2 * elementT::degree, fields::scalar_field_c bendingFieldT,
        fields::scalar_field_c shearFieldT>
    constexpr auto timoshenko_stiffness(
        const bendingFieldT & bendingfield, const shearFieldT & shearField);

    // advection matrix block factory
    template <
        class elementT, int doe = 2 * elementT::degree - 1, fields::vector_field_c velocityFieldT>
    constexpr auto advection(const velocityFieldT & velocity);

    // diffusion matrix block factory
    template <
        class elementT, int doe = 2 * elementT::degree - 1,
        fields::tensor_field_c diffusivityFieldT>
    constexpr auto diffusion(const diffusivityFieldT & diffusivity);

    // stiffness matrix block factory
    template <
        class elementT, int doe = 2 * elementT::degree - 1,
        fields::tensor_field_c elasticModulusFieldT>
    constexpr auto stiffness(const elasticModulusFieldT & elastic_modulus);

    // reaction matrix block factory
    template <
        class elementT, int doe = 2 * elementT::degree, fields::scalar_field_c reactionRateFieldT>
    constexpr auto reaction(const reactionRateFieldT & reaction_rate);

    // mass matrix block factory
    template <
        class elementT, int doe = 2 * elementT::degree, fields::scalar_field_c massDensityFieldT>
    constexpr auto mass(const massDensityFieldT & mass_density);

    // source term vector block factory
    template <class elementT, int doe = 2 * elementT::degree, fields::scalar_field_c sourceFieldT>
    constexpr auto source(const sourceFieldT & source);

}


// end of file
