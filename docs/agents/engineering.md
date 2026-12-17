# Engineering principles

- Prefer composition when it keeps responsibilities independent and clear.
- Keep each component focused on a cohesive responsibility; avoid controllers that coordinate unrelated concerns.
- Reuse a shared function or method when it represents behavior used in multiple places.
- Name values that represent meaningful domain concepts instead of scattering unexplained literals.
- Keep state changes behind operations when they need to preserve an invariant; use ordinary Python attributes when they do not.
