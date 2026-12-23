# DiracZcrit: Lean 4 development for the finite-nucleus Dirac-Coulomb critical charge

Zero Mathlib, Lean v4.36.0, zero sorry, zero custom axioms. Companion to
the paper; section and equation numbers in the table are those of the working proof notes.

| Module | Content |
|---|---|
| `Pruefer` | amplitude and angle identities (1.2), (1.3); integrating factor of (3.1) |
| `Wronskian` | Lemma 3.3 comparison identity, general kappa, with mass |
| `Exterior` | massless Coulomb exterior: conserved Q = a N + 2 G F, critical a = 1 solutions |
| `Window` | sign of d ln(N/r^2) massless and massive (Section 7), convexity step, max ordering |
| `Axioms` | `#print axioms` for every theorem |

Status: Pass 3 ran `lake build` (toolchain v4.36.0): "Build completed successfully (12 jobs)".
All 11 theorems depend only on propext, Classical.choice, Quot.sound; the output of the axiom
check is in `../results/lean_audit.txt`. ODE existence and comparison analysis is not formalized.
