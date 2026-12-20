// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


namespace mito::io::summit {

    // mesh writer alias
    template <mesh::mesh_c meshT, geometry::coordinate_map_c coordMapT>
    requires(utilities::same_dim_c<meshT, coordMapT>)
    using mesh_writer_t = MeshSummitWriter<meshT, coordMapT>;

    // the type of mesh (either CG or DG)
    enum GalerkinMeshType { CG, DG };
}


// end of file
