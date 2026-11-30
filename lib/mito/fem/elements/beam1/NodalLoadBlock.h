// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::fem::blocks {

    template <class finiteElementT>
    class NodalLoadBlock {

      public:
        // my finite element type
        using element_type = finiteElementT;


        // my elementary shape
        using elementary_shape = tensor::vector_t<element_type::n_nodes>;


      public:
        // constructor
        NodalLoadBlock(const elementary_shape & load) : _load(load) {}

      public:
        // compute the elementary contribution of this block
        template <class elementT>
        requires element_of_type_c<elementT, element_type>
        auto compute(const elementT &) const -> elementary_shape
        {
            // the coordinates of the quadrature point
            auto x = element.parametrization()(1.0);

            auto load = elementary_shape{ 0.0, 0.0 };

            if (x == mito::vector<3>{ 1.0, 0.0 })
                load = _load;

            return load;
        }

      private:
        // the nodal load field field
        elementary_shape _load;
    };
}

// namespace mito


// end of file
