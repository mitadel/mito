// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::geometry {

    // factory for coordinates from brace-enclosed initializer list
    // NOTE: code that includes {geometry} reaches it through the factory of a coordinate system,
    // e.g. {cartesian<2>::coordinates({ 1.0, 0.0 })}; layers below {geometry} (e.g. {fields}) call
    // it directly
    template <coordinates_c coordT>
    constexpr auto coordinates(mito::tensor::scalar_t (&&coords)[coordT::dim])
    {
        return coordT(std::move(coords));
    }

}


// end of file
