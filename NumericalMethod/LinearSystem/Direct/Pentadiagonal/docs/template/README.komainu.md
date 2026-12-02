# Pentadiagonal

## Forward sweep

### Row 0

```math
{{
  updated(main_diagonal(0))
  =
  fraction(
    1,
    main_diagonal(0)
  )
}}
```

```math
{{
  updated(inner_upper_diagonal(0))
  =
  updated(main_diagonal(0))
  *
  inner_upper_diagonal(0)
}}
```

```math
{{
  updated(outer_upper_diagonal(0))
  =
  updated(main_diagonal(0))
  *
  outer_upper_diagonal(0)
}}
```

```math
{{
  updated(inout(0))
  =
  updated(main_diagonal(0))
  *
  inout(0)
}}
```

### Row 1

```math
{{
  updated(inner_lower_diagonal(1))
  =
  inner_lower_diagonal(1)
}}
```

```math
{{
  updated(main_diagonal(1))
  =
  fraction(
    1,
    main_diagonal(1) - updated(inner_lower_diagonal(1)) * updated(inner_upper_diagonal(0))
  )
}}
```

```math
{{
  updated(inner_upper_diagonal(1))
  =
  updated(main_diagonal(1))
  *
  (
    inner_upper_diagonal(1)
    -
    updated(inner_lower_diagonal(1))
    *
    updated(outer_upper_diagonal(0))
  )
}}
```

```math
{{
  updated(outer_upper_diagonal(1))
  =
  updated(main_diagonal(1))
  *
  outer_upper_diagonal(1)
}}
```

```math
{{
  updated(inout(1))
  =
  updated(main_diagonal(1))
  *
  (
    inout(1)
    -
    updated(inner_lower_diagonal(1))
    *
    updated(inout(0))
  )
}}
```

### Other rows

${{ index }} = 2, 3, \cdots, {{ dof - 1 }}$

```math
{{
  updated(inner_lower_diagonal(index))
  =
  inner_lower_diagonal(index)
  -
  outer_lower_diagonal(index)
  *
  updated(inner_upper_diagonal(index - 2))
}}
```

```math
{{
  updated(main_diagonal(index))
  =
  fraction(
    1,
    main_diagonal(index)
    -
    updated(inner_lower_diagonal(index))
    *
    updated(inner_upper_diagonal(index - 1))
    -
    outer_lower_diagonal(index)
    *
    updated(outer_upper_diagonal(index - 2))
  )
}}
```

```math
{{
  updated(inner_upper_diagonal(index))
  =
  updated(main_diagonal(index))
  *
  (
    inner_upper_diagonal(index)
    -
    updated(inner_lower_diagonal(index))
    *
    updated(outer_upper_diagonal(index - 1))
  )
}}
```

```math
{{
  updated(outer_upper_diagonal(index))
  =
  updated(main_diagonal(index))
  *
  outer_upper_diagonal(index)
}}
```

```math
{{
  updated(inout(index))
  =
  updated(main_diagonal(index))
  *
  (
    inout(index)
    -
    updated(inner_lower_diagonal(index))
    *
    updated(inout(index - 1))
    -
    outer_lower_diagonal(index)
    *
    updated(inout(index - 2))
  )
}}
```

## Backward substitution

### Last row

```math
{{
  final(inout(dof - 1))
  =
  updated(inout(dof - 1))
}}
```

### Second-last row

```math
{{
  final(inout(dof - 2))
  =
  updated(inout(dof - 2))
  -
  updated(inner_upper_diagonal(dof - 2))
  *
  final(inout(dof - 1))
}}
```

### Other rows

${{ index }} = {{ dof - 3 }}, {{ dof - 4 }} \cdots, 0$

```math
{{
  final(inout(index))
  =
  updated(inout(index))
  -
  updated(inner_upper_diagonal(index))
  *
  final(inout(index + 1))
  -
  updated(outer_upper_diagonal(index))
  *
  final(inout(index + 2))
}}
```

## Summary

The following terms are pre-computed:

```math
{{ updated(outer_lower_diagonal(index)) }}
\equiv
{{ outer_lower_diagonal(index) }},
```

```math
{{ updated(inner_lower_diagonal(index)) }}
\equiv
\begin{cases}
  \text{undefined} & {{ index = 0 }}, \\
  {{ inner_lower_diagonal(index) }} & {{ index = 1 }}, \\
  {{
    inner_lower_diagonal(index)
    -
    outer_lower_diagonal(index)
    *
    updated(inner_upper_diagonal(index - 2))
  }} & {{ index }} = 2, 3, \cdots, {{ dof - 1 }},
\end{cases}
```

```math
{{ updated(main_diagonal(index)) }}
\equiv
\begin{cases}
  {{
    fraction(
      1,
      main_diagonal(index)
    )
  }} & {{ index = 0 }}, \\
  {{
    fraction(
      1,
      main_diagonal(index)
      -
      updated(inner_lower_diagonal(index))
      *
      updated(inner_upper_diagonal(index - 1))
    )
  }} & {{ index = 1 }}, \\
  {{
    fraction(
      1,
      main_diagonal(index)
      -
      updated(inner_lower_diagonal(index))
      *
      updated(inner_upper_diagonal(index - 1))
      -
      outer_lower_diagonal(index)
      *
      updated(outer_upper_diagonal(index - 2))
    )
  }} & {{ index }} = 2, 3, \cdots, {{ dof - 1 }},
\end{cases}
```

```math
{{ updated(inner_upper_diagonal(index)) }}
\equiv
\begin{cases}
  {{
    updated(main_diagonal(index))
    *
    inner_upper_diagonal(index)
  }} & {{ index = 0 }}, \\
  {{
    updated(main_diagonal(index))
    *
    (
      inner_upper_diagonal(index)
      -
      updated(inner_lower_diagonal(index))
      *
      updated(outer_upper_diagonal(index - 1))
    )
  }} & {{ index }} = 1, 2, \cdots, {{ dof - 1 }},
\end{cases}
```

```math
{{ updated(outer_upper_diagonal(index)) }}
\equiv
{{
  updated(main_diagonal(index))
  *
  outer_upper_diagonal(index)
}}
\quad
{{ index }} = 0, 1, \cdots, {{ dof - 1 }},
```

which are used to update ${{ inout(index) }}$:

```math
{{
  updated(inout(index))
}}
\equiv
\begin{cases}
  {{
    updated(main_diagonal(index))
    *
    inout(index)
  }} & {{ index = 0 }}, \\
  {{
    updated(main_diagonal(index))
    *
    (
      inout(index)
      -
      updated(inner_lower_diagonal(index))
      *
      updated(inout(index - 1))
    )
  }} & {{ index = 1 }}, \\
  {{
    updated(main_diagonal(index))
    *
    (
      inout(index)
      -
      updated(inner_lower_diagonal(index))
      *
      updated(inout(index - 1))
      -
      updated(outer_lower_diagonal(index))
      *
      updated(inout(index - 2))
    )
  }} & {{ index }} = 2, 3, \cdots, {{ dof - 1 }},
\end{cases}
```

```math
{{
  final(inout(index))
}}
\equiv
\begin{cases}
  {{
    updated(inout(index))
  }} & {{ index = dof - 1 }}, \\
  {{
    updated(inout(index))
    -
    updated(inner_upper_diagonal(index))
    *
    final(inout(index + 1))
  }} & {{ index = dof - 2 }}, \\
  {{
    updated(inout(index))
    -
    updated(inner_upper_diagonal(index))
    *
    final(inout(index + 1))
    -
    updated(outer_upper_diagonal(index))
    *
    final(inout(index + 2))
  }} & {{ index }} = {{ dof - 3 }}, {{ dof - 4 }}, \cdots, 0.
\end{cases}
```

