# How math-first codes express d, ♯, ⋆ and ∇ on fields, coordinates and manifolds

Research for [#137](https://github.com/mitadel/mito/issues/137), a child of the map [#136](https://github.com/mitadel/mito/issues/136). Its findings feed:

- [#138](https://github.com/mitadel/mito/issues/138): which operator is primitive, and where the metric comes from;
- [#139](https://github.com/mitadel/mito/issues/139): coordinate basis or orthonormal frame;
- [#140](https://github.com/mitadel/mito/issues/140): how forms are represented for d and ⋆;
- [#141](https://github.com/mitadel/mito/issues/141): the spec, including submanifolds and finite elements.

The aim is to do better than these codes, not to copy them. For each code, this note records where it reads like the mathematics and where it falls short. It ends with design lessons for mito, not a recommendation. Terms follow `GLOSSARY.md`. The other codes say "chart" where mito says **coordinate system** (on a metric space) or **parametrization** (on a manifold element); this note uses "chart" only when quoting them.

Sources are primary: official documentation and source code, pinned to commits where line numbers matter (UFL `0adb58dd`, firedrakeproject/fiat `82e8599a`, PyDEC `c181202c`, SymPy `sympy-1.14.0`, Sage `develop`), plus the founding papers.

## 1. mito today (baseline)

- **Operators** (`lib/mito/operators/differential.h`): `gradient`, `divergence` and the tensor divergence are Cartesian partial derivatives, `functions::derivative<I>`. Their results are correct only when the field's coordinate system is Cartesian. `gradient(f, g)` returns g⁻¹ ∂f, the raised gradient in the coordinate basis of whatever coordinates f takes, with g passed explicitly. There is no d, ⋆, curl, Laplacian or ∇.
- **Metric space** (`lib/mito/geometry/euclidean_metric_space.h`): the metric space is a type, `euclidean_metric_space<coordsT>`, with static members `e<I>`, `g`, `g_inv`, `dx<I>`, `w` and `metric_equivalent` (♯ and ♭). So the metric reaches a call through a context object, and the coordinate system selects it at compile time.
- **Representation of vectors in polar and spherical coordinates** (`geometry/polar/basis.h`, `geometry/spherical/basis.h`): the coordinate basis vector ∂/∂θ is stored as the array `r * e_1`. That array holds its components in the **orthonormal frame** (ê_r, ê_θ). The metric `g = diag(1, r²)`, however, is the matrix in the **coordinate basis**.
  - The dual basis `dx<I>` is built through the metric, as `(g⁻¹ e_I) · v`, rather than as the metric-free dual basis.
  - These pairings come out right for orthogonal coordinates: `tests/mito.lib/manifolds/polar_gradient.cc` checks ♯(df) = ∂_r f e_r + r⁻² ∂_θ f e_θ, whose array is the physical components (∂_r f, r⁻¹ ∂_θ f).
  - But an array alone does not say which basis it is in. By my reading, ♭ of a vector (`metric_equivalent(vector)`, which contracts with `g_inv`) maps e_θ to dθ instead of r² dθ. No test covers ♭ of a vector. This should be checked before #139 settles the representation.
- **Pullback metric** (`geometry/metric.h`): `pullback_metric` computes Jᵀ g(φ) J from a parametrization φ.
- **Finite element gradient** (`fem/elements/tri1/IsoparametricTriangleP1.h`): the element computes `J * gradient(φ_a, Jᵀ g J)`, i.e. J (Jᵀ g J)⁻¹ ∂_ξ φ_a. For a submanifold this is the same formula UFL lowers to (§2). It is written by hand in each finite element class.
- **Forms** (`tensor/Form.h`, `wedge.h`): a form is a closure over vectors, with wedge up to order 3. Components can be recovered only by contraction, α(e_i).

## 2. UFL (FEniCS/FEniCSx) and Firedrake

**Primitive operator.** The primitive is the Cartesian partial derivative. `Grad` appends one axis of length gdim, the dimension of physical space ([differentiation.py#L311-L356](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/differentiation.py#L311-L356)). The other operators are lowered to `.dx(i)` ([operators.py#L385-L467](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/operators.py#L385-L467), [apply_algebra_lowering.py#L167-L212](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/algorithms/apply_algebra_lowering.py#L167-L212)):

```
grad(v)[i, j]       = v[i].dx(j)    # derivative index last
div(T)[:]           = T[:, i].dx(i) # contracts the last index
nabla_grad(v)[i, j] = v[j].dx(i)    # derivative index first
nabla_div(T)[:]     = T[i, :].dx(i)
```

- `curl` is special-cased by shape (2D scalar, 2D vector, 3D vector); any other shape raises an error ([differentiation.py#L548-L560](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/differentiation.py#L548-L560)).
- There is no Laplacian operator; users write `div(grad(u))`. `perp` exists only in 2D.

**d and ⋆.** `exterior_derivative(f)` exists, but it is a lookup on the Sobolev space of f's element ([operators.py#L734-L800](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/operators.py#L734-L800)): H1 gives `grad`, HCurl gives `curl`, HDiv gives `div`, L2 gives zero. A k-form is identified with its vector proxy, and the element decides which proxy is meant. UFL has no Hodge star, wedge, interior product or codifferential.

**Metric, coordinates and basis.** All are implicit, global and Cartesian. The mesh is the only context. There is no metric object and no curvilinear operator: for an axisymmetric problem the user writes the scale factors by hand from `x = SpatialCoordinate(mesh)`.

**Finite elements and submanifolds.**
- `apply_derivatives` rewrites `grad(o)` as `K_ji ReferenceGrad(o)[..., j]`, with K = `JacobianInverse` ([apply_derivatives.py#L993-L1006](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/algorithms/apply_derivatives.py#L993-L1006)).
- On an immersed mesh (gdim > tdim, the manifold dimension), K is lowered to the pseudo-inverse (JᵀJ)⁻¹Jᵀ, and detJ to √det(JᵀJ) times `CellOrientation` ([compound_expressions.py#L36-L78](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/compound_expressions.py#L36-L78), [apply_geometry_lowering.py#L80-L130](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/algorithms/apply_geometry_lowering.py#L80-L130)).
- So `grad` on a surface is the surface gradient in ambient Cartesian components. The induced metric JᵀJ appears only inside those lowerings, never as an object the user can name. This is the same formula as mito's J (Jᵀ g J)⁻¹ ∂_ξ, with g = I.
- Pullbacks of the element basis are named maps ([pullback.py](https://github.com/FEniCS/ufl/blob/0adb58dd/ufl/pullback.py)): `ContravariantPiola` (1/detJ) J, `CovariantPiola` Kᵀ, `DoubleCovariantPiola` Kᵀ σ K, and others.
- On manifolds the user must call `mesh.init_cell_orientations(...)` by hand ([Firedrake docs](https://github.com/firedrakeproject/firedrake/blob/master/docs/source/variational-problems.rst#immersed-manifolds)).

**Firedrake's FEEC support.** Elements are registered with a Sobolev space and a mapping, e.g. `N1curl` is HCurl with covariant Piola, `RT` is HDiv with contravariant Piola, and `Regge` is HEin with double covariant Piola ([elementlist.py#L87-L204](https://github.com/firedrakeproject/fiat/blob/82e8599a/finat/ufl/elementlist.py#L87-L204)). `feec_element` maps Arnold–Falk–Winther names (`P-`, `P`, `Q-`, `S`, with form degree k) onto these families. Its source comment admits that the proxy is ambiguous in 2D: "We always map to edge elements in 2D, don't know how to differentiate otherwise?" ([elementlist.py#L273-L319](https://github.com/firedrakeproject/fiat/blob/82e8599a/finat/ufl/elementlist.py#L273-L319)).

**Reads like the math:**
- `inner(grad(u), grad(v))*dx` reads like a textbook weak form.
- The Piola maps are named after the transformations they implement.
- The AFW periodic-table names are available for element choice.

**Falls short:**
- Every operator is Cartesian; there is no metric object and no curvilinear coordinate system.
- d is a dispatch on a Sobolev label, ⋆ is missing, and forms are vector proxies, ambiguous in 2D.
- `curl` and `perp` are special-cased by dimension.
- The index conventions (`grad` versus `nabla_grad`, `div` versus `nabla_div`) live only in docstrings.
- On manifolds the metric is hidden, and the orientation is a manual step.

Papers: Alnæs et al., "Unified Form Language", ACM TOMS 2014, <https://doi.org/10.1145/2566630>; Rognes, Ham, Cotter, McRae, "Automating the solution of PDEs on the sphere and other manifolds in FEniCS 1.2", GMD 2013, <https://doi.org/10.5194/gmd-6-2099-2013>.

## 3. PyDEC (discrete exterior calculus and Whitney forms)

**Primitives are d and ⋆**, acting on `cochain(complex, k, is_primal)` ([cochain.py#L63-L135](https://github.com/hirani/pydec/blob/c181202c/pydec/pydec/dec/cochain.py#L63-L135)).
- **d** is the sparse signed incidence (coboundary) matrix. It is metric-free and exact, so d∘d = 0 holds by construction.
- **⋆** is diagonal, dual volume over primal volume on the circumcentric dual ([simplicial_complex.py#L166-L181](https://github.com/hirani/pydec/blob/c181202c/pydec/pydec/dec/simplicial_complex.py#L166-L181)).
- **Derived operators**: δ = (−1)^{n(k−1)+1} ⋆d⋆ and `laplace_derham` = dδ + δd. grad, div and curl are not named; they are d at the appropriate degree.

**Metric.** The metric enters only through the vertex coordinates, via volumes and circumcenters. Users never see components, coordinate systems or bases. Surface meshes in 3D work, because primal volumes are unsigned when the simplex order is below the dimension ([simplicial_complex.py#L206-L223](https://github.com/hirani/pydec/blob/c181202c/pydec/pydec/dec/simplicial_complex.py#L206-L223)). Whitney inner products use barycentric gradients through a pseudo-inverse ([innerproduct.py#L22-L71](https://github.com/hirani/pydec/blob/c181202c/pydec/pydec/fem/innerproduct.py#L22-L71)).

**Reads like the math:**
- A Darcy solve is written `bmat([[(-mu/k)*sc[1].star, sc[1].d.T], [sc[1].d, None]])` ([driver.py#L25-L42](https://github.com/hirani/pydec/blob/c181202c/Examples/DarcyFlow/driver.py#L25-L42)).
- d is topological and ⋆ is the only place geometry enters, which is exactly the split the mathematics makes.

**Falls short:**
- It is lowest order only.
- The circumcentric ⋆ is positive only on well-centered (or Delaunay) meshes.
- It has no vector- or tensor-valued forms, so it cannot express ∇v or div σ.

Paper: Bell & Hirani, "PyDEC: Software and Algorithms for Discretization of Exterior Calculus", ACM TOMS 39(1), 2012, <https://doi.org/10.1145/2382585.2382588>.

## 4. sympy.diffgeom and sympy.vector

**sympy.diffgeom** ([docs](https://docs.sympy.org/latest/modules/diffgeom.html), [diffgeom.py](https://github.com/sympy/sympy/blob/sympy-1.14.0/sympy/diffgeom/diffgeom.py)):
- **Coordinate systems and fields.** A `CoordSystem` carries transformation relations to other systems ([rn.py](https://github.com/sympy/sympy/blob/sympy-1.14.0/sympy/diffgeom/rn.py) predefines `R2_r`, `R2_p`, `R3_s`, …). Fields are **closures**: a `BaseVectorField` applied to a scalar field is a directional derivative, and forms are evaluated on vector fields with `rcall`. Everything is in the **coordinate basis** (`e_theta` = ∂/∂θ); there are no orthonormal frames.
- **The primitive is d.** `Differential(f)` is the exterior derivative, with df(v) = v(f). Higher forms use the invariant (commutator) formula, and `Differential(Differential(...))` returns 0 (DG#L1206-L1313).
- **Other operators.** `WedgeProduct`, `TensorProduct` and `LieDerivative` are provided.
- **The metric is a plain expression** passed to each function that needs it, e.g. `metric_to_Christoffel_2nd(TP(dx, dx) + TP(dy, dy))`. These functions return component arrays, not closures. `CovarDerivativeOp(v, christoffel)` takes the Christoffel array, not the metric. ♭ is partial evaluation (`metric.rcall(e_y)` gives `3*dy`).
- **Missing.** There is no ♯, ⋆, codifferential, grad, div, Laplacian, pullback or embedding.

Reads like the math: d, ∧ and ⊗ are real operators on objects that do not depend on coordinates, evaluation `w(v1, v2)` matches the notation, and d∘d = 0 is structural.

Falls short:
- Closures and bare arrays are mixed.
- The metric is re-passed at every call, and ∇ sees only Christoffel symbols.
- There is no ⋆ or ♯, and so no vector calculus.
- Mixing coordinate systems raises `NotImplementedError` (DG#L1650).

**sympy.vector** ([coordsysrect.py](https://github.com/sympy/sympy/blob/sympy-1.14.0/sympy/vector/coordsysrect.py), [operators.py](https://github.com/sympy/sympy/blob/sympy-1.14.0/sympy/vector/operators.py)):
- `CoordSys3D('S', transformation='spherical')` creates a curvilinear system; custom transformations must be orthogonal.
- `gradient`, `divergence`, `curl` and `laplacian` use hard-coded Lamé coefficients, with components in the **orthonormal frame**.
- Scope: 3D only, orthogonal coordinates only, vectors only (no ∇v, no div σ), and no manifolds.
- It is the classical engineering-handbook approach: each operator is a separate formula, and nothing is derived from anything else.

## 5. Mathematica (Wolfram Language)

- **Grad** ([Grad](https://reference.wolfram.com/language/ref/Grad.html)): `Grad[f, {r, θ}, "Polar"]`. The coordinate variables and the coordinate system are passed **at every call**.
  - For a scalar it "returns a vector in the orthonormal basis associated with chart".
  - On an array it appends the derivative index as the **last** slot.
  - `Grad[{1,1,1}, {r,θ,ϕ}, "Spherical"]` is nonzero, because constant orthonormal components are not a constant field.
- **Div** contracts the **last** index ([Div](https://reference.wolfram.com/language/ref/Div.html)).
- **Curl** in n dimensions maps an array of depth k to one of depth n−k−1, documented as "proportional to an antisymmetrized Grad followed by a call to HodgeDual" ([Curl](https://reference.wolfram.com/language/ref/Curl.html)).
- **Laplacian** is div grad on scalars and is not componentwise on vectors in curvilinear charts ([Laplacian](https://reference.wolfram.com/language/ref/Laplacian.html)).
- **Where the metric comes from.** A "chart" is a name, `{coordsys, dim}` or `{coordsys, metric, dim}`, with the metric taken from a **named catalogue** (Euclidean, or sphere charts such as `{"Stereographic", {"Sphere", r}}`) ([CoordinateChartData](https://reference.wolfram.com/language/ref/CoordinateChartData.html)). I found no documented way to supply an arbitrary metric or an embedding map.
  - On Euclidean charts the operators are "computed by transforming to Cartesian coordinates" and back.
  - `TransformedField` converts orthonormal components between charts ([TransformedField](https://reference.wolfram.com/language/ref/TransformedField.html)).
- **Forms.** `HodgeDual` is purely algebraic on arrays: a contraction with `LeviCivitaTensor`, with no metric ([HodgeDual](https://reference.wolfram.com/language/ref/HodgeDual.html)). `TensorWedge` is an antisymmetrized array product. There is no `ExteriorDerivative` (the reference page returns 404).

Reads like the math:
- One-line operators that extend to tensors.
- Consistent index conventions: Grad appends the last slot and Div contracts it.
- The physical components engineers expect.
- Sphere coordinate systems are built in.

Falls short:
- The coordinate system is repeated at every call.
- Results are bare lists whose orthonormal basis is implicit; the coordinate basis is never exposed.
- The metric comes only from a catalogue.
- There is no d, and ⋆ ignores the metric, so the exterior calculus and the vector calculus are disconnected.

## 6. SageMath manifolds (SageManifolds)

Docs base: <https://doc.sagemath.org/html/en/reference/manifolds/>; source base: <https://github.com/sagemath/sage/blob/develop/src/sage/manifolds/>.

**Objects.**
- **Fields are independent of the frame.** "A given tensor field is then described by its sets of components in each vector frame, with automatic change-of-frame transformations" ([sagemanifolds.obspm.fr](https://sagemanifolds.obspm.fr/)).
- **Euclidean space.** `E.<r,ph> = EuclideanSpace(coordinates='polar')` creates a metric space with three frames: the Cartesian frame, the coordinate frame (∂/∂r, ∂/∂ph), and the orthonormal frame (e_r, e_ph), where e_ph = (1/r) ∂/∂ph.
- **The orthonormal frame is the default.** `EuclideanPlane.__init__` contains "The default frame is the polar coordinate frame; we change it to the orthonormal polar frame" (`differentiable/examples/euclidean.py`), and the 3D spherical and cylindrical spaces do the same.

**Primitives and derived operators.** The free functions `grad`, `div`, `curl` and `laplacian` in `operators.py` only call methods on their argument. The methods are composed exactly as the identities read:
- grad f = ♯ df: `self.differential().up(metric)` (`differentiable/scalarfield.py`).
- div t contracts ∇t on the **last** index: `nabla(self).trace(n_con-1, n_con)`. A covariant last index is first raised with g, so div σ = tr ∇σ♯ (`differentiable/tensorfield.py`).
- curl v = ♯ ⋆ d ♭ v: `self.down(metric).exterior_derivative().hodge_dual(metric).up(metric)`, in 3D only (`differentiable/vectorfield.py`).
- Δ = tr ∇∇♯, the Laplace–Beltrami operator, not dδ + δd. The ∇t convention puts the derivative index **last** (`differentiable/affine_connection.py`).

So d and ∇ are **both** primitive, and ♯/♭ (`up`/`down`) and ⋆ (`hodge_dual`) take the metric as an argument.

**How the metric enters.**
- `gradient(metric=None)`, `divergence(metric=None)`, `laplacian(metric=None)` and `hodge_dual(metric=None)` default to `self._domain.metric()`. The field knows its manifold, and the manifold knows its metric.
- A second metric can be passed: `f.gradient(h)` gives grad_h(f). The free functions cannot take one, however.
- `hodge_dual` on a scalar field requires the metric argument.

**Frames appear only when reading components:**

```
sage: f.gradient().display()
grad(f) = cos(phi) e_r - sin(phi) e_phi
sage: f.gradient().display(M.polar_coordinates().frame())
grad(f) = cos(phi) ∂/∂r - sin(phi)/r ∂/∂phi
```

**Forms.**
- A `DiffForm` stores fully antisymmetric components per frame (`CompFullyAntiSym`).
- d is computed in a **coordinate frame**: components are converted there first, then partial derivatives are accumulated into the antisymmetric slots (`differentiable/diff_form.py`).
- ⋆ contracts with the metric volume form `g.volume_form(p)`, with a 1/p! factor.
- `*` is the tensor product, not the wedge (`a.wedge(b) == a*b - b*a`). Wedge and interior product are named methods.

**Submanifolds.**
- A submanifold is declared with `N = Manifold(2, 'N', ambient=M, structure='Riemannian')` and `N.set_embedding(phi, inverse=...)`.
- `N.metric()` is then the induced metric, `first_fundamental_form() = immersion.pullback(ambient_metric)`. `second_fundamental_form`, `shape_operator` and `mean_curvature` are also provided, for hypersurfaces only (`differentiable/pseudo_riemannian_submanifold.py`).
- `f.gradient()` on N is therefore the intrinsic surface gradient. Getting the ambient vector P∇f needs `pushforward` and `project` composed by hand.

**Numerics.** It is symbolic only (Sage's SR or sympy). There are no meshes, finite elements or quadrature.

Reads like the math, the closest of all the codes:
- A field is one object, and a frame is a view chosen when reading or writing components.
- The derived operators are composed exactly as their identities read.
- The induced metric is the pullback, by name.
- The orthonormal frame is the default where engineers expect it.

Falls short:
- It is symbolic and slow (docstrings are full of `# long time`).
- Each manifold has one structural metric; other metrics are possible only through method arguments, not through the free functions.
- Choosing a frame takes verbose `(frame, chart)` pairs.
- `hodge_dual` instead of ⋆, and a named `wedge` method because `*` already means ⊗.
- Δ is Laplace–Beltrami, which on forms differs from the Hodge Laplacian in sign and curvature terms.
- `curl` exists only in 3D, and extrinsic geometry only for hypersurfaces.
- There is no finite element story at all.

## 7. Comparison at a glance

| | Primitive | Metric enters via | Components the user sees in curvilinear coordinates | Forms | d / ⋆ | Submanifolds / finite elements |
|---|---|---|---|---|---|---|
| UFL / Firedrake | Cartesian ∂ | implicit, Cartesian | Cartesian only | vector proxies chosen by Sobolev label | dispatch to grad/curl/div / none | pseudo-inverse of J; Piola maps; metric hidden |
| PyDEC | d, ⋆ | vertex coordinates (volumes) | none (cochains) | cochains | coboundary matrix / dual over primal volume | surfaces in 3D; lowest-order Whitney only |
| sympy.diffgeom | d | expression passed to each function | coordinate basis | closures | invariant formula / none | none |
| sympy.vector | ∇ via Lamé coefficients | coordinate system (orthogonal, 3D) | orthonormal frame | none | none | none |
| Mathematica | ∇ (Grad), via Cartesian | coordinate system argument at every call, metric from a catalogue | orthonormal frame, implicit | arrays | none / algebraic, no metric | catalogue sphere coordinate systems only |
| SageManifolds | d and ∇ | field → manifold → metric; optional argument | any frame; orthonormal by default on Euclidean spaces | antisymmetric components per frame | coordinate-frame formula / volume form | induced metric by pullback; no finite elements |
| mito today | Cartesian ∂ | metric-space type (static members), or `g` argument | arrays in the orthonormal frame, basis e_I is the coordinate basis, g in the coordinate basis | closures | none / none | pullback metric; J (JᵀgJ)⁻¹∂_ξ by hand per element |

## 8. Design lessons and opportunities for mito

These are inputs to the grilling tickets, not decisions.

### For #138: which operator is primitive, and where the metric comes from

1. **No code has both one metric-aware ∇ and an exact, metric-free d on finite elements.** SageManifolds has d and ∇ but no discretization. PyDEC has an exact d and a geometric ⋆ but no tensors. UFL has neither, only Cartesian partials. A framework where d is metric-free and ∇ is derived from g, tied by ∇f = df on scalars and dω = Alt ∇ω on forms, would be new for a finite element code.
2. **SageManifolds is the proof that "compose as the identities read" works**: grad = ♯d, curl = ♯⋆d♭, div = tr ∇, Δ = tr ∇∇♯. Its weak point is not the composition but where the metric comes from. The structural metric is attached to the manifold, a second metric needs a method argument, and the free functions accept no metric. mito's metric space type is already a better context object than Sage's "the manifold's one metric", because it can be a different type for the parametric space (the pullback metric) and for physical space.
3. **The metric problem that defeats every code is the parametric space of a finite element.** UFL hides JᵀJ inside a pseudo-inverse; PyDEC hides it inside volumes. mito already names it (`pullback_metric`) and computes J (Jᵀ g J)⁻¹ ∂_ξ φ, which is (d φ)♯ in the pullback metric, pushed forward by J. If d is metric-free and ♯ takes its metric from the space the field lives on, the element formula becomes `J * sharp(d(φ))` in the pullback metric space, and it stops being a formula in each finite element class. No surveyed code makes that step explicit.
4. **Passing the coordinate system at every call, as Mathematica does, is the clearest anti-pattern**: the coordinate system is a property of the field. mito's fields already carry their coordinate type, so the metric can be deduced from the field's metric space without any argument, as in Sage. The open question is where the field learns its metric space: today the coordinate type alone implies the Euclidean metric, which is wrong for parametric coordinates.

### For #139: coordinate basis or orthonormal frame

5. **Engineering-facing codes show orthonormal components** (Mathematica, sympy.vector, and Sage's default on Euclidean spaces). **Geometry-facing codes use the coordinate basis** (sympy.diffgeom, and Sage's coordinate frames). Only Sage keeps the field independent of the frame and makes the frame a choice when reading or writing components, with `display(frame)` and `v[frame, :]`. That separation, rather than the choice of a default, is what reads like the mathematics.
6. **The d formula needs a coordinate frame; the user wants the orthonormal frame.** Sage converts to the coordinate frame for d and back for display. Any representation in mito must make that conversion structural, not an accident of pairing.
7. **mito already mixes the two** (§1): arrays hold orthonormal components while g and dx<I> are in the coordinate basis. The test results are correct for orthogonal coordinates, but nothing in the type records which basis an array is in, and ♭ of a vector looks wrong. Whatever #139 decides, the basis should become part of the type of a field's components, so that a mismatch fails to compile.

### For #140: representation of forms for d and ⋆

8. **Closures alone cannot support d.** sympy.diffgeom manages it only with a symbolic algebra underneath: d is the commutator formula over symbolic vector fields. Every code that computes d concretely holds components: Sage (antisymmetric components per frame, coordinate-frame formula), PyDEC (cochain values) and UFL (vector proxies). This supports option (a) of #140, a form field holding its components as expression trees in the basis dx^{i₁} ∧ … ∧ dx^{iₚ}, or a hybrid where the closure is kept for evaluation.
9. **⋆ is the only metric-dependent operator of the exterior calculus, and no code gets it fully right.**
   - Mathematica's `HodgeDual` ignores the metric.
   - UFL and sympy.diffgeom have no ⋆.
   - PyDEC's ⋆ is geometric but valid only on well-centered meshes.
   - Sage's ⋆ is correct (contraction with the metric volume form), but spelled `hodge_dual`.

   mito already has the metric volume form w, so ⋆α defined by α ∧ ⋆β = ⟨α, β⟩ w, built from g and w, would be mathematically honest and would come directly from objects mito already has.
10. **Vector proxies are a trap.** UFL's "forms" are vector fields labeled by a Sobolev space, and the proxy is ambiguous in 2D, as the FInAT source admits. If mito keeps forms as forms and provides ♯/♭ and ⋆ explicitly, then grad, curl and div are derived names, not separate operators, and `curl` works in 2D and 3D from one definition: ⋆d♭ gives a scalar in 2D, and ♯⋆d♭ a vector in 3D.
11. **Notation:** Sage uses `*` for ⊗ and so has no infix wedge. In C++ mito can choose its operators; the notation question (∧, ⋆, ♯, ♭ as functions or operators) is worth settling alongside the representation.

### For #141: spec, submanifolds and finite elements

12. **Index conventions must be stated once, in the spec.** UFL has two conventions side by side (`grad` and `nabla_grad`). Mathematica and Sage agree on one: the derivative index is the last slot of ∇t, and div contracts the last index. mito's current `divergence(tensor)` contracts ∂_I σ_{KI}, which also matches. Adopting that convention explicitly makes div σ = tr ∇σ unambiguous.
13. **Submanifolds:**
    - Sage takes the induced metric as the pullback and gives the intrinsic surface gradient for free, but leaves P∇f, the ambient tangential vector, to the user. UFL gives only the ambient one.
    - mito could offer both by name: grad on the manifold's own metric space (intrinsic), and its pushforward J grad (ambient), which is exactly what the isoparametric element computes today.
    - Orientation, a manual call in Firedrake, follows from mito's oriented simplices.
14. **Piola maps as named pushforwards.** UFL names the covariant and contravariant Piola maps. In mito's language these are the pushforwards of 1-forms (J^{−T}) and of (n−1)-forms or vector densities ((1/det J) J) along the parametrization. Naming them as pullbacks and pushforwards of forms, rather than after Piola, would tie future H(curl) and H(div) elements to d and ⋆ instead of to a table of labels.
