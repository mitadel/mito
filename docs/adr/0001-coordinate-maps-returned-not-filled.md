# Coordinate maps are returned, not filled

A call that creates points from nothing returns the coordinate map that places them; a call that adds points to coordinates that already exist takes that map and extends it. So the summit reader returns `auto [mesh, coord_map] = io::summit::reader<cell_t, coords_t>(stream)` instead of filling a map passed in, and a node is made with `auto node = geometry::node<D>()` and placed with `coord_map.insert(node->point(), coords)` instead of `geometry::node(coord_map, coords)`. The coordinate map stays a passive record keyed by points, and its interface speaks only of points: points come from the point cloud, and the map only records where they are. This lets one coordinate map serve mesh-based and mesh-free discretizations side by side. The coordinate type is a required template argument of the reader because it states what the file is expected to contain.

## Consequences

- Coordinate maps follow meshes: move construction is allowed, copying and move assignment are not. Views such as `Manifold` (through its `Atlas`) refer to a mesh and a coordinate map that someone else owns, and must be built after both are in their final place.
- `mesh::tetra` still extends the coordinate map it is given, because the refined mesh reuses the original nodes and other manifolds may share that map. This is a compromise, not an ideal: revisit it if refinement finds a better shape.

## Considered Options

- **A batch factory**, `auto [coord_map, n0, n1] = geometry::nodes<coords_t>(...)`: one call per set of nodes, but it hides that each node gets its coordinates in a map.
- **A node overload of `insert`**, `auto node = coord_map.insert(geometry::node<D>(), coords)`: places a node in one line, but makes the coordinate map's interface mention nodes, which a mesh-free discretization never has.
- **Coordinate maps that create points**, `coord_map.node(coords)`: reads well, but makes the map more than a record of coordinates.
- **A combined mesh-with-coordinates object** returned by the reader: hides that one mesh can be paired with several coordinate maps.
- **`Manifold` owning its coordinate map**: several manifolds share one map (a body and its boundary), so owning would mean copies that can disagree, or shared ownership.
