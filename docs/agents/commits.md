# Commit messages

```
<path>: <title>

<description>
```

- **Path**: the deepest folder that holds every change, relative to the repo root (`lib/mito/linalg/petsc`, `docs`, `tests`). When the commit touches a single file below the root, name the file (`lib/mito/linalg/concepts.h`). When that folder is the root itself, as for a change to the top-level `CMakeLists.txt` or one spanning several top-level folders, leave out the path and the colon and start with the title.
- **Title**: lowercase, imperative, no trailing period. Wrap code identifiers in braces: `lib/mito/linalg: move header {concepts.h} to directory {linalg}`.
- **Description**: add one after a blank line when the commit is not trivial. Say what changed and why, in prose.
