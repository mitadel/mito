# Commit messages

```
<path>: <title>

<description>
```

- **Path**: the deepest folder that holds every change, relative to `lib/mito/` for library code (`linalg/petsc`, `mesh`) and to the repo root otherwise (`.devcontainer`, `docs`, `tests`). When the commit touches a single file, name the file (`linalg/concepts.h`).
- **Title**: lowercase, imperative, no trailing period. Wrap code identifiers in braces: `linalg: move header {concepts.h} to directory {linalg}`.
- **Description**: add one after a blank line when the commit is not trivial. Say what changed and why, in prose.
