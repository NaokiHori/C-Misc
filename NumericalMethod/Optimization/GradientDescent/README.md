# Gradient descent

## Method

We aim at finding the minimum of a function $f \left( \vec{x} \right)$ iteratively following

```math
\vec{x}^{n + 1}
:=
\vec{x}^n
-
\eta
\nabla f \left( \vec{x}^n \right),
```

where the superscripts denote the iteration.
$\eta$ determines the step size, which is adjusted by requesting Armijo condition:

```math
f \left( \vec{x}^{n + 1} \right)
\le
f \left( \vec{x}^n \right)
-
C
\eta
\left\| \nabla f \left( \vec{x}^n \right) \right\|^2,
```

where $C$ is an ad-hoc constant between 0 and 1.
The step size keeps shrinking until the above condition is fulfilled.

NOTE: the first-order Taylor expansion gives

```math
f \left( \vec{x}^{n + 1} \right)
=
f \left(
    \vec{x}^n
    -
    \eta
    \nabla f \left( \vec{x}^n \right)
\right)
\approx
f \left( \vec{x}^n \right)
-
\eta
\left\| \nabla f \left( \vec{x}^n \right) \right\|^2.
```

## Reference

- [Backtracking line search - Wikipedia](https://en.wikipedia.org/w/index.php?title=Backtracking_line_search&oldid=1380951903)
- [Rosenbrock function - Wikipedia](https://en.wikipedia.org/w/index.php?title=Rosenbrock_function&oldid=1386579925)
