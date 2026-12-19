## Agent skills

### Issue tracker

Issues are tracked in GitHub Issues for mitadel/mito (via the `gh` CLI). See `docs/agents/issue-tracker.md`.

### Triage labels

Default five-role vocabulary (needs-triage, needs-info, ready-for-agent, ready-for-human, wontfix). See `docs/agents/triage-labels.md`.

### Domain docs

Single-context: one root `GLOSSARY.md` plus `docs/adr/`. See `docs/agents/domain.md`.

### Task-specific guidance

Load the guidance relevant to the task:

- Design or refactoring: [Engineering principles](docs/agents/engineering.md)
- Comments, doc comments, or other agent-facing docs: [Documentation](docs/agents/documentation.md)
- Writing or reviewing C++: [C++ module conventions](docs/agents/cpp-conventions.md)
- Building, registering or running tests: [Building and testing](docs/agents/testing.md)
- Writing a commit message: [Commit messages](docs/agents/commits.md)
