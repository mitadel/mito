# MiTo

MiTo is a C++/Python framework for high performance computational modeling of multi-physics systems. This glossary covers the language of the whole framework, from topology, geometry and meshes, through functions, fields and manifolds, to discretization, weak forms, linear systems and parallel execution.

## Topology

**Repository**:
The collection of every entity of one kind, such as **points** or **simplices**, which issues each entity its identity. An entity exists only while its repository holds it.

**Vertex**:
A topological entity of order 0, with an identity and connectivity but no position. Unlike other simplices, a vertex is unoriented.

**Simplex**:
An oriented segment, triangle or tetrahedron, defined by its connectivity alone.
_Avoid_: Oriented simplex (except to contrast with a footprint)

**Footprint**:
The unoriented simplex shared by a simplex and its flip.
_Avoid_: Unoriented simplex

**Orientation**:
The sign, +1 or -1, of a simplex relative to its footprint.

**Composition**:
The ordered N+1 oriented simplices of order N-1 that make up a simplex of order N.

**Flip**:
The simplex with the same footprint and the opposite orientation.

**Diagonal flip**:
The replacement of two triangles that share an edge with the two triangles that share the opposite diagonal.
_Avoid_: Flip, edge flip

**Order**:
The number N for a simplex or cell with N+1 vertices: 1 for a segment, 2 for a triangle, 3 for a tetrahedron.
_Avoid_: Dimension, degree

## Geometry

**Point**:
A fixed location in physical space. A point has an identity but no coordinates of its own: every coordinate map that includes a point agrees on its location.
_Avoid_: Position

**Point cloud**:
The **repository** of all **points** in physical space of one **dimension**. Every point belongs to it, whether or not a **mesh** or a **coordinate map** uses it.

**Node**:
A vertex bound to a point: a geometric simplex of order 0. A node can exist outside a mesh.
_Avoid_: Mesh node (as a separate concept), discretization node

**Geometric simplex**:
A simplex whose vertices are bound to points through nodes. It can exist outside a mesh.

**Dimension**:
The number of coordinates of physical space. A triangle in 3D space has order 2 and dimension 3.

**Coordinate system**:
A way of describing locations in space by numbers, such as Cartesian, polar or spherical, together with its coordinate functions and basis.
_Avoid_: Coordinate type, geometry

**Coordinate map**:
The assignment of coordinates, in one coordinate system, to a set of points. Converting a coordinate map to another coordinate system changes the coordinates, not the points.
_Avoid_: Coordinate system, placement, chart

**Metric space**:
Physical space together with a metric, such as the Euclidean metric. A coordinate system determines how the metric's components are written, but the metric does not depend on it.

**Metric volume form**:
The volume form that a metric space induces. It gives the measure of a simplex of any order.

**Measure**:
The size of a geometric simplex, whatever its order: length for a segment, area for a triangle, volume for a tetrahedron.
_Avoid_: Volume (except for order 3), size

**Reference simplex**:
The fixed simplex in parametric space from which geometric simplices of the same order are mapped.

**Director**:
A vector from the first node of a geometric simplex to one of its other nodes. A geometric simplex of order N has N directors.

## Functions and fields

**Function**:
A map from inputs of one kind, such as coordinates or scalars, to outputs of another, which can be composed, combined algebraically and differentiated.
_Avoid_: Functor, lambda

**Field**:
A function of the coordinates in one coordinate system, whose values are scalars, vectors, tensors or forms.
_Avoid_: Using "field" for a discrete field

**Operator**:
A map from fields to fields, such as the gradient or the divergence.
_Avoid_: Using "operator" for an assembled matrix or a bilinear form

## Meshes

**Mesh**:
A collection of cells of the same shape. Each vertex of a mesh has exactly one node in that mesh, but different meshes can bind the same vertex to different nodes. A mesh need not be conforming. A mesh holds no coordinates: a **coordinate map** places its points, and the same mesh can be paired with several coordinate maps.
_Avoid_: Grid, DG mesh

**Conforming mesh**:
A mesh in which neighbouring cells share the same nodes along their common subcell. Finite element solves require one.

**Cell**:
A geometric simplex in its role as one of the pieces of a mesh.
_Avoid_: Element, mesh element

**Subcell**:
A lower-order piece of a cell. In purely topological contexts, a subsimplex.

**Facet**:
A subcell of order one less than its cell: an edge of a triangle, or a face of a tetrahedron.

**Face**:
A subcell of order 2.
_Avoid_: Using "face" for a facet of any order

**Edge**:
A subcell of order 1. "Segment" names the shape; "edge" names its role in a cell.

**Boundary**:
The facets of a given mesh's cells that do not also appear in that mesh with the opposite orientation. The boundary of a partition includes its cuts with other partitions.

**Filter**:
The mesh of the oriented subcells of order I of a mesh's cells. A subcell appears once for each time it occurs in a composition, with the orientation it has there, so repetitions are expected.
_Avoid_: Skeleton, wireframe

**Duplicate**:
A cell with the same footprint as another cell of the same mesh.
_Avoid_: Topological duplicate

**Oriented duplicate**:
A duplicate that also has the same orientation.
_Avoid_: Geometrical duplicate

**Refinement**:
The replacement of every cell of a mesh by its subdivision. Refinement keeps a conforming mesh conforming.

**Subdivision**:
The uniform split of one cell of order N into 2^N cells, using the midpoints of its edges.

**Tetra**:
The algorithm that refines a mesh of simplices by uniform subdivision, one or more times.

**Physical boundary**:
The boundary of the full, unpartitioned mesh, where boundary conditions apply.

## Manifolds

**Manifold**:
A continuous shape in physical space that a mesh approximates.
_Avoid_: Domain, geometry

**Manifold dimension**:
The number of independent directions within a manifold: 1 for a curve, 2 for a surface, 3 for a solid. It equals the order of the cells that approximate the manifold.
_Avoid_: Dimension (reserved for physical space), order (reserved for simplices and cells)

**Submanifold**:
A manifold whose manifold dimension is less than the dimension of physical space, such as a curve in the plane or a surface in 3D space.

**Parametrization**:
The map from the reference simplex onto a cell in physical space.
_Avoid_: Chart, isoparametric map

**Atlas**:
The collection of parametrizations, one per cell, that covers a manifold.
_Avoid_: Chart (for its members)

**Manifold element**:
A cell equipped with a parametrization in physical space.
_Avoid_: Element

## Discretization

**Finite element**:
A manifold element equipped with shape functions and discretization nodes.
_Avoid_: Element

**Degree**:
The polynomial degree of a finite element's shape functions.
_Avoid_: Order

**Discretization node**:
A node of a finite element, which carries degrees of freedom. Each discretization node is attached to one subcell of a cell: a vertex, an edge, a face or the cell itself. It need not coincide with a node of the mesh: second-degree triangles also have one on each edge.
_Avoid_: Node

**Discrete field**:
Values attached to the nodes or discretization nodes of a mesh, one for each.
_Avoid_: Field

**Continuous Galerkin**:
A discretization in which all cells that have a subcell share the discretization nodes attached to it.
_Avoid_: CG mesh

**Discontinuous Galerkin**:
A discretization in which each cell has its own discretization nodes, even on the subcells it shares with other cells. One node of the mesh then has several discretization nodes. Discontinuity comes from the discretization, never from the mesh.
_Avoid_: DG mesh

**Shape function**:
One of the polynomials on the reference simplex of a finite element, one for each of its discretization nodes.

**Isoparametric**:
Said of a finite element whose parametrization is built from its own shape functions.
_Avoid_: Isoparametric map (the map is a parametrization)

**Quadrature rule**:
A set of quadrature points on a reference simplex, each with a weight, that approximates integrals over a cell.

**Quadrature point**:
A point of a quadrature rule, given in parametric coordinates.

**Function space**:
The finite elements of one kind that cover a manifold, together with the constraints on their discretization nodes.
_Avoid_: FE space, discretization

**Degree of freedom**:
One scalar unknown carried by a discretization node. A scalar field has one per discretization node; a vector field has several.
_Avoid_: Unknown (as a noun)

**Finite element field**:
A discrete field on the discretization nodes of a function space, read through its shape functions as a field over the manifold.
_Avoid_: FEM field, nodal field

**Localization**:
The restriction of a field to one finite element, as a function of parametric coordinates.

## Constraints

**Constraint**:
A rule that prescribes the values of some degrees of freedom of a function space.

**Dirichlet condition**:
A constraint that prescribes the values of a field at the discretization nodes of a given mesh, usually part of the physical boundary.

**Constrained node**:
A discretization node whose value a constraint prescribes. It gets no equation number.
_Avoid_: Boundary node

**Free node**:
A discretization node that no constraint prescribes. Each of its degrees of freedom gets an equation number.
_Avoid_: Interior node

## Weak forms

**Weak form**:
A pair of blocks: a bilinear block for the left-hand side and a linear block for the right-hand side.
_Avoid_: Weakform, variational form

**Block**:
An integral term of a weak form, whose evaluation on a finite element gives an elementary matrix (a bilinear block) or an elementary vector (a linear block). Blocks can be added and multiplied.
_Avoid_: Using "block" for a sub-matrix, kernel, integrand

**Evaluation**:
The computation of a block on one finite element, which gives an elementary matrix or an elementary vector.
_Avoid_: Assembly (reserved for the global sum)

**Elementary matrix**:
The contribution of a bilinear block on one finite element, indexed by its discretization nodes.
_Avoid_: Local matrix, element matrix

**Elementary vector**:
The contribution of a linear block on one finite element, indexed by its discretization nodes.
_Avoid_: Elementary right-hand side, local vector, element vector

**Assembly**:
The summing of elementary matrices and elementary vectors into the linear system, by equation number. Constrained nodes contribute no rows.

**Equation number**:
The row of the linear system assigned to a degree of freedom of a free node.
_Avoid_: DOF index

## Linear systems and solvers

**Discrete system**:
A weak form posed on a function space, together with its equation numbers and its linear system.

**Linear system**:
The matrix, right-hand side and solution vector of a discrete system.
_Avoid_: Matrix system

**Linear solver**:
What turns a discrete system into a finite element field: it assembles the linear system, solves it and reads back the solution.

**Matrix solver**:
The backend algorithm that solves a linear system, such as a Krylov method.
_Avoid_: Linear solver

**Backend**:
The external linear algebra library behind a linear system, such as PETSc.

## Parallel execution

**Task**:
One of the parallel processes taking part in a run, identified by its task id, an integer from 0 to the number of tasks minus 1.
_Avoid_: Rank, process, worker

**Partition**:
The subset of a mesh's cells assigned to a single task by the mesh partitioner. Partitions do not overlap: every cell belongs to exactly one partition, and each task holds exactly one partition.
_Avoid_: Subdomain, local mesh, chunk

**Remote contribution**:
A matrix or vector entry that a task assembles into the row of a discretization node owned by another task. The task sends it to that owner, which adds it to its row.
_Avoid_: Off-process entry, ghost contribution

**Shared node**:
A discretization node touched by cells from more than one partition.
_Avoid_: Interface node, halo node, boundary node (that term is reserved for the physical boundary)

**Owner**:
The single task responsible for a discretization node's equation: the lowest-numbered task whose partition touches that node.
_Avoid_: Master, home rank

**Owned node**:
A discretization node whose owner is the current task. Every discretization node is owned by exactly one task.

**Global ID**:
An identifier for a mesh vertex or discretization node that is the same on every task and does not depend on memory addresses.
_Avoid_: Global index, tag
